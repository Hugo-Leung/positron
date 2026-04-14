#pragma once
#include "G4VSensitiveDetector.hh"

class SiSD : public G4VSensitiveDetector {
public:
  explicit SiSD(const G4String& name);
  ~SiSD() override = default;

  void Initialize(G4HCofThisEvent* hce) override;
  G4bool ProcessHits(G4Step* step, G4TouchableHistory*) override;
  void EndOfEvent(G4HCofThisEvent*) override;
};
