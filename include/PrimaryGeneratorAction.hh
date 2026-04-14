#pragma once
#include "G4VUserPrimaryGeneratorAction.hh"
#include "globals.hh"

class G4ParticleGun;

class PrimaryGeneratorAction : public G4VUserPrimaryGeneratorAction {
public:
  PrimaryGeneratorAction();
  ~PrimaryGeneratorAction() override;

  void GeneratePrimaries(G4Event* event) override;

private:
  G4ParticleGun* fGunEplus = nullptr;
  G4ParticleGun* fGunEminus = nullptr;
  void SetRandomVertex(G4double radius, G4double& x, G4double& y, G4double& z);
};
