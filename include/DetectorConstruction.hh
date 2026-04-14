#pragma once
#include "G4VUserDetectorConstruction.hh"
#include "globals.hh"

class G4LogicalVolume;
class G4VPhysicalVolume;

class DetectorConstruction : public G4VUserDetectorConstruction {
public:
  DetectorConstruction();
  ~DetectorConstruction() override;

  G4VPhysicalVolume* Construct() override;
  G4LogicalVolume* GetTargetLV() const { return fTargetLV; }

private:
  G4LogicalVolume* fWorldLV = nullptr;
  G4LogicalVolume* fTargetLV = nullptr;
  
  void ConstructCollimator();
  void ConstructMaterials();
  void ConstructMagnet();
  void ConstructSpectrometers();
  void AttachSensitiveDetectors();

  void PlaceDetectorPlane(G4int armId, G4int planeId, G4double angle);
};
