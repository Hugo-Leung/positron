#include "PrimaryGeneratorAction.hh"
#include "Constants.hh"
#include "UserData.hh"

#include "G4ParticleGun.hh"
#include "G4ParticleTable.hh"
#include "G4Event.hh"
#include "G4SystemOfUnits.hh"
#include "G4LorentzVector.hh"
#include "G4PhysicalConstants.hh"
#include "Randomize.hh"
#include "GlobalSettings.hh"
#include <cmath>

using namespace SimConfig;

PrimaryGeneratorAction::PrimaryGeneratorAction() {
  fGunEplus = new G4ParticleGun(BEAM_PARTICLES_PER_EVENT);
  fGunEminus = new G4ParticleGun(BEAM_PARTICLES_PER_EVENT);
  auto* eplus = G4ParticleTable::GetParticleTable()->FindParticle("e+");
  auto* eminus = G4ParticleTable::GetParticleTable()->FindParticle("e-");
  fGunEplus->SetParticleDefinition(eplus);
  fGunEminus->SetParticleDefinition(eminus);
}

PrimaryGeneratorAction::~PrimaryGeneratorAction() { delete fGunEplus; delete fGunEminus; }

void PrimaryGeneratorAction::SetRandomVertex(G4double radius, G4double& x, G4double& y, G4double& z) {
  //const double r = radius * G4UniformRand();
  //const double a = G4UniformRand() * 2.0 * M_PI;
  x = radius * (0.5 - G4UniformRand());
  y = radius * (0.5 - G4UniformRand());
  z = G4UniformRand() * TARGET_THICKNESS - TARGET_THICKNESS/2 + TARGET_Z_CENTER;
}

void PrimaryGeneratorAction::GeneratePrimaries(G4Event* event) {
  G4double x=0, y=0, z=0;
  SetRandomVertex(BEAM_RADIUS, x, y, z);
  if(globalSettings->gunMode<=2){
    fGunEplus->SetParticlePosition({x, y, z});
    fGunEminus->SetParticlePosition({x, y, z});

    //first generate the unifrom distribution in CM frame, then boost to lab frame
    //BEAM_ENERGY is the kinetic energy of the incoming electron, so the total energy is BEAM_ENERGY + electron mass
    G4double E_total = BEAM_ENERGY + CLHEP::electron_mass_c2;
    G4double p_mag = std::sqrt(E_total*E_total - CLHEP::electron_mass_c2*CLHEP::electron_mass_c2);
    G4double E_cm = std::sqrt(2*CLHEP::electron_mass_c2*E_total+2*CLHEP::electron_mass_c2*CLHEP::electron_mass_c2);
    G4double p_cm = std::sqrt(E_cm*E_cm/4 - CLHEP::electron_mass_c2*CLHEP::electron_mass_c2);
    G4double theta_cm = G4UniformRand()*(globalSettings->thetaMax-globalSettings->thetaMin)+globalSettings->thetaMin; // uniform in cos(theta)
    G4double phi_cm = G4UniformRand() * (globalSettings->phiMax-globalSettings->phiMin)+globalSettings->phiMin; // uniform in phi
    G4double boost_beta = p_cm / (E_cm/2);
    G4double boost_gamma = 1.0 / std::sqrt(1 - boost_beta*boost_beta);
    G4LorentzVector p_cm_plus(p_cm*std::sin(theta_cm)*std::cos(phi_cm), p_cm*std::sin(theta_cm)*std::sin(phi_cm), p_cm*std::cos(theta_cm), E_cm/2);
    G4LorentzVector p_lab_plus = p_cm_plus.boost(0, 0, boost_beta);
    G4LorentzVector p_cm_minus(-p_cm*std::sin(theta_cm)*std::cos(phi_cm), -p_cm*std::sin(theta_cm)*std::sin(phi_cm), -p_cm*std::cos(theta_cm), E_cm/2);
    G4LorentzVector p_lab_minus = p_cm_minus.boost(0, 0, boost_beta);
    fGunEplus->SetParticleMomentumDirection(p_lab_plus.vect().unit());
    fGunEplus->SetParticleEnergy(p_lab_plus.e() - CLHEP::electron_mass_c2);
    fGunEminus->SetParticleMomentumDirection(p_lab_minus.vect().unit());
    fGunEminus->SetParticleEnergy(p_lab_minus.e() - CLHEP::electron_mass_c2);

    if (globalSettings->gunMode == 0) {
      fGunEminus->GeneratePrimaryVertex(event);
      fGunEplus->GeneratePrimaryVertex(event);
    } else if (globalSettings->gunMode == 1) {
      fGunEminus->GeneratePrimaryVertex(event);
    } else if (globalSettings->gunMode == 2) {
      fGunEplus->GeneratePrimaryVertex(event);
    }
  
    G4int eventID = event->GetEventID();
    UserData::gEvt.eventID = eventID;

    // Record beam into per-event cache (MeV, mm)
    UserData::RecordBeam(BEAM_ENERGY/MeV, x/mm, y/mm, z/mm);
    UserData::RecordCM(theta_cm, phi_cm, p_cm/MeV);
    UserData::RecordLabPlus(p_lab_plus);
    UserData::RecordLabMinus(p_lab_minus);
  }else if (globalSettings->gunMode==3){
    fGunEminus->SetParticlePosition({x, y, BEAM_Z_START});
    fGunEminus->SetParticleMomentumDirection(G4ThreeVector(0, 0, 1));
    fGunEminus->SetParticleEnergy(BEAM_ENERGY);
    fGunEminus->GeneratePrimaryVertex(event);
    G4int eventID = event->GetEventID();
    UserData::gEvt.eventID = eventID;

    // Record beam into per-event cache (MeV, mm)
    UserData::RecordBeam(BEAM_ENERGY/MeV, x/mm, y/mm, BEAM_Z_START/mm);
  }else if (globalSettings->gunMode==4){
    fGunEplus->SetParticlePosition({x, y, BEAM_Z_START});
    fGunEplus->SetParticleMomentumDirection(G4ThreeVector(0, 0, 1));
    fGunEplus->SetParticleEnergy(BEAM_ENERGY);
    fGunEplus->GeneratePrimaryVertex(event);
    G4int eventID = event->GetEventID();
    
    UserData::gEvt.eventID = eventID;
    UserData::RecordBeam(BEAM_ENERGY/MeV, x/mm, y/mm, BEAM_Z_START/mm);
  }
  
}

