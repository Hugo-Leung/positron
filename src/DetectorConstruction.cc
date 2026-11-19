#include "DetectorConstruction.hh"
#include "Constants.hh"
#include "SiSD.hh"

#include "G4NistManager.hh"
#include "G4Material.hh"
#include "G4Box.hh"
#include "G4Tubs.hh"
#include "G4SubtractionSolid.hh"
#include "G4LogicalVolume.hh"
#include "G4PVPlacement.hh"
#include "G4SDManager.hh"
#include "G4UniformMagField.hh"
#include "G4FieldManager.hh"
#include "G4ChordFinder.hh"
#include "G4RotationMatrix.hh"
#include "G4SystemOfUnits.hh"
#include "G4VisAttributes.hh"
#include "G4Colour.hh"
#include "G4LogicalVolumeStore.hh"

#include <sstream>
#include <cmath>

using namespace SimConfig;

DetectorConstruction::DetectorConstruction() {}
DetectorConstruction::~DetectorConstruction() {}

void DetectorConstruction::ConstructMaterials() {
  auto* nist = G4NistManager::Instance();
  nist->FindOrBuildMaterial(MAT_WORLD);
  nist->FindOrBuildMaterial(MAT_TARGET);
  nist->FindOrBuildMaterial(MAT_DETECTOR);
  nist->FindOrBuildMaterial(MAT_COLLIMATOR);
  nist->FindOrBuildMaterial("G4_AIR");
  nist->FindOrBuildMaterial(MAT_BEAMDUMP);
  // Build borated polyethylene for beamdump walls
  if (!G4Material::GetMaterial(MAT_BEAMDUMP_WALL)) {
    //HDPE density ~0.95 g/cm3, add 5% boron by weight
    G4double density = 0.95*g/cm3;
    G4Material* boratedPoly = new G4Material(MAT_BEAMDUMP_WALL, density, 3);
    boratedPoly->AddElement(nist->FindOrBuildElement("B"), 0.05);
    boratedPoly->AddElement(nist->FindOrBuildElement("C"), 0.475);
    boratedPoly->AddElement(nist->FindOrBuildElement("H"), 0.475);
  }
}

G4VPhysicalVolume* DetectorConstruction::Construct() {
  ConstructMaterials();

  // World
  auto* worldMat = G4NistManager::Instance()->FindOrBuildMaterial(MAT_WORLD);
  auto* worldSolid = new G4Box("WorldSolid", WORLD_SIZE_X/2, WORLD_SIZE_Y/2, WORLD_SIZE_Z/2);
  fWorldLV = new G4LogicalVolume(worldSolid, worldMat, "WorldLV");
  auto* worldPV = new G4PVPlacement(nullptr, {}, fWorldLV, "WorldPV", nullptr, false, 0);
  fWorldLV->SetVisAttributes(new G4VisAttributes(G4Colour(0.9,0.9,0.9,0.05)));

  // Target
  auto* feMat = G4NistManager::Instance()->FindOrBuildMaterial(MAT_TARGET);
  auto* targetSolid = new G4Box("TargetSolid", TARGET_SIZE_X/2, TARGET_SIZE_Y/2, TARGET_THICKNESS/2);
  fTargetLV = new G4LogicalVolume(targetSolid, feMat, "TargetLV");
  new G4PVPlacement(nullptr, {0,0,TARGET_Z_CENTER}, fTargetLV, "TargetPV", fWorldLV, false, 0);
  fTargetLV->SetVisAttributes(new G4VisAttributes(G4Colour::Red()));


// ===== Collimator (W, 1 cm thick), hole same as magnet aperture =====
  ConstructCollimator();

  // Magnet aperture with uniform By
  ConstructMagnet();

  // Spectrometers
  ConstructSpectrometers();

  // Sensitive detectors
  AttachSensitiveDetectors();

  return worldPV;
}


void DetectorConstruction::ConstructCollimator() {
  auto* wMat = G4NistManager::Instance()->FindOrBuildMaterial(MAT_COLLIMATOR);

  auto* outer = new G4Box("CollimatorOuter",
                          COLLIMATOR_OUTER_X/2,
                          COLLIMATOR_OUTER_Y/2,
                          COLLIMATOR_THICKNESS/2);

  auto* hole  = new G4Box("CollimatorHole",
                          COLLIMATOR_HOLE_X/2,
                          COLLIMATOR_HOLE_Y/2,
                          COLLIMATOR_THICKNESS/2);

  auto* colSolid = new G4SubtractionSolid("CollimatorSolid", outer, hole);
  auto* colLV    = new G4LogicalVolume(colSolid, wMat, "CollimatorLV");
  for (int i=0; i<1; i++){
    std::ostringstream name;
    name << "CollimatorPV_" << i;
    new G4PVPlacement(nullptr, {0,0,COLLIMATOR_Z_CENTER[i]}, colLV, name.str(), fWorldLV, false, i);
  }
  auto* vis = new G4VisAttributes(G4Colour(0.4,0.4,0.4,0.8));
  vis->SetForceSolid(true);
  colLV->SetVisAttributes(vis);
}


void DetectorConstruction::ConstructMagnet() {
  auto* vacMat = G4NistManager::Instance()->FindOrBuildMaterial(MAT_MAGNET);
  for (int i=0; i<1; i++){
    std::ostringstream name;
    name << "MagnetPV_" << i;
    auto* magSolid = new G4Box("MagnetSolid", MAGNET_APERTURE_X[i]/2, MAGNET_APERTURE_Y[i]/2, MAGNET_LENGTH[i]/2);
    auto* magLV = new G4LogicalVolume(magSolid, vacMat, "MagnetLV");
    new G4PVPlacement(nullptr, {0,0,MAGNET_Z_CENTER[i]}, magLV, name.str(), fWorldLV, false, 0);
    magLV->SetVisAttributes(new G4VisAttributes(G4Colour(0.2,0.2,1.0,0.2)));

    auto* magField = new G4UniformMagField(G4ThreeVector(0.0, MAGNET_BY[i], 0.0));
    auto* fieldMgr = new G4FieldManager(magField);
    fieldMgr->SetChordFinder(new G4ChordFinder(magField));
    magLV->SetFieldManager(fieldMgr, true);

    /*if (i==0) {
      // Place beamdump within first magnet
      auto* gdMat = G4NistManager::Instance()->FindOrBuildMaterial("G4_GRAPHITE");
      auto* dumpWallMat = G4NistManager::Instance()->FindOrBuildMaterial(MAT_BEAMDUMP_WALL);
      auto* dumpSolid = new G4Tubs("BeamDumpSolid", 0, BEAMDUMP_RADIUS, BEAMDUMP_THICKNESS/2, 0, 2*M_PI);
      auto* dumpLV = new G4LogicalVolume(dumpSolid, dumpWallMat, "BeamDumpLV");
      new G4PVPlacement(nullptr, {0,0,BEAMDUMP_Z_CENTER}, dumpLV, "BeamDumpPV", magLV, false, 0);

      auto* innerSolid = new G4Tubs("BeamDumpInner", 0, BEAMDUMP_R_INNER, BEAMDUMP_L_INNER/2, 0, 2*M_PI);
      auto* innerLV = new G4LogicalVolume(innerSolid, gdMat, "BeamDumpInnerLV");
      new G4PVPlacement(nullptr, {0,0, (-BEAMDUMP_THICKNESS/2 + BEAMDUMP_L_INNER/2)}, innerLV, "BeamDumpInnerPV", dumpLV, false, 0);
      auto* vis = new G4VisAttributes(G4Colour(0.6,0.3,0.0,0.8));
      vis->SetForceSolid(true);
      dumpLV->SetVisAttributes(vis);
      innerLV->SetVisAttributes(new G4VisAttributes(G4Colour(0.3,0.3,0.3,0.8)));
    }*/
  }
}

void DetectorConstruction::ConstructSpectrometers() {
  for (int arm = 0; arm < DET_NARMS; ++arm) {
    for (int plane = 0; plane < DET_NPLANES; ++plane) {
      G4double x = ARM_X[plane];
      PlaceDetectorPlane(arm, plane, x);
    }
  }
}

void DetectorConstruction::PlaceDetectorPlane(G4int armId, G4int planeId, G4double x) {
  auto* siMat = G4NistManager::Instance()->FindOrBuildMaterial(MAT_DETECTOR);

  G4double width = DET_WIDTHS[planeId];
  auto* siSolid = new G4Box("SiPlaneSolid", width/2, DET_HEIGHT/2, DET_THICKNESS/2);
  auto* siLV    = new G4LogicalVolume(siSolid, siMat, "SiPlaneLV");
  G4double xpos = (armId==0 ? -1 : 1) * (width/2+x);
  const G4ThreeVector pos (xpos, 0.0, DET_Z[planeId]);
  const G4int copyNo = armId*10 + planeId;
  std::ostringstream name;
  name << "SiPlanePV_arm" << armId << "_pl" << planeId;

  new G4PVPlacement(nullptr, pos, siLV, name.str(), fWorldLV, false, copyNo);

  auto* vis = new G4VisAttributes(armId==0 ? G4Colour(0.0,1.0,0.0,0.4) : G4Colour(1.0,0.6,0.0,0.4));
  siLV->SetVisAttributes(vis);
}


void DetectorConstruction::AttachSensitiveDetectors() {
  auto* sdManager = G4SDManager::GetSDMpointer();
  auto* siSD = new SiSD("SiSD");
  sdManager->AddNewDetector(siSD);

  auto* lvStore = G4LogicalVolumeStore::GetInstance();
  for (auto* lv : *lvStore) {
    if (lv->GetName() == "SiPlaneLV") {
      lv->SetSensitiveDetector(siSD);
    }
  }
}
