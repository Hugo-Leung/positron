#include "SiSD.hh"
#include "Constants.hh"
#include "UserData.hh"

#include "G4Step.hh"
#include "G4SDManager.hh"
#include "G4ThreeVector.hh"
#include "G4SystemOfUnits.hh"
#include "G4VPhysicalVolume.hh"
#include "G4AnalysisManager.hh"

SiSD::SiSD(const G4String& name) : G4VSensitiveDetector(name) {}

void SiSD::Initialize(G4HCofThisEvent*) {}

G4bool SiSD::ProcessHits(G4Step* step, G4TouchableHistory*) {
  auto* pre  = step->GetPreStepPoint();

  const G4double edep = step->GetTotalEnergyDeposit();
  const G4double time = pre->GetGlobalTime();

  const G4ThreeVector posGlobalWorld = pre->GetPosition();
  const G4ThreeVector targetCenter(0.0, 0.0, SimConfig::TARGET_Z_CENTER);
  const G4ThreeVector posGlobalRelToTarget = posGlobalWorld - targetCenter;
  const auto& topTransform = pre->GetTouchable()->GetHistory()->GetTopTransform();
 const G4ThreeVector posLocal = topTransform.TransformPoint(posGlobalWorld);

  const int copyNo  = pre->GetTouchable()->GetVolume()->GetCopyNo();
  const int armID   = copyNo / 10;
  const int planeID = copyNo % 10;

  const int trackID = step->GetTrack()->GetTrackID();
  const int pdg     = step->GetTrack()->GetDefinition()->GetPDGEncoding();
  const int eventID = UserData::gEvt.eventID;

  // Fill Hits ntuple
  auto* man = G4AnalysisManager::Instance();
  const int nt = 2; // Hits

  man->FillNtupleIColumn(nt, 0, eventID);
  man->FillNtupleIColumn(nt, 1, armID);
  man->FillNtupleIColumn(nt, 2, planeID);
  man->FillNtupleIColumn(nt, 3, trackID);
  man->FillNtupleIColumn(nt, 4, pdg);
  man->FillNtupleDColumn(nt, 5, edep/MeV);
  man->FillNtupleDColumn(nt, 6, time/ns);

  man->FillNtupleDColumn(nt, 7,  posGlobalRelToTarget.x()/mm);
  man->FillNtupleDColumn(nt, 8,  posGlobalRelToTarget.y()/mm);
  man->FillNtupleDColumn(nt, 9,  posGlobalRelToTarget.z()/mm);

  man->FillNtupleDColumn(nt, 10, posLocal.x()/mm);
  man->FillNtupleDColumn(nt, 11, posLocal.y()/mm);
  man->FillNtupleDColumn(nt, 12, posLocal.z()/mm);

  man->AddNtupleRow(nt);

  // Per-plane hits counter
  UserData::IncHit(armID, planeID);
  return true;
}

void SiSD::EndOfEvent(G4HCofThisEvent*) {}
