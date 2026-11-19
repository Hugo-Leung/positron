#include "PrimaryGeneratorMessenger.hh"
#include "GlobalSettings.hh"

#include "G4SystemOfUnits.hh"

#include "G4NistManager.hh"
#include "G4PhysListFactory.hh"
#include "G4RunManager.hh"
#include "G4UImanager.hh"


PrimaryGeneratorMessenger::PrimaryGeneratorMessenger(PrimaryGeneratorAction* pga):myPrimaryGeneratorAction(pga)
{
    setGenDir = new G4UIdirectory("/set/");
    setGenDir->SetGuidance("Primary generator action control (Event generator, beam parameters, etc.).");
    setGunModeCmd = new G4UIcmdWithAnInteger("/set/gunMode", this);
    setGunModeCmd->SetGuidance("Set gun mode: 0 (default, e+ and e-), 1 (e- Only), 2 (e+ Only), 3 (e- beam), 4 (e+ beam)");
    setGunModeCmd->SetParameterName("gunMode", false);
    setGunModeCmd->SetRange("gunMode >= 0 && gunMode <= 4");
    setGunModeCmd->AvailableForStates(G4State_PreInit, G4State_Idle);

    setThetaMinCmd = new G4UIcmdWithADoubleAndUnit("/set/thetaMin", this);
    setThetaMinCmd->SetGuidance("Set minimum theta for generated particles");
    setThetaMinCmd->SetParameterName("thetaMin", false);
    setThetaMinCmd->SetRange("thetaMin >= 0 && thetaMin <= 180");
    setThetaMinCmd->SetDefaultUnit("deg");
    setThetaMinCmd->AvailableForStates(G4State_PreInit, G4State_Idle);

    setThetaMaxCmd = new G4UIcmdWithADoubleAndUnit("/set/thetaMax", this);
    setThetaMaxCmd->SetGuidance("Set maximum theta for generated particles");
    setThetaMaxCmd->SetParameterName("thetaMax", false);
    setThetaMaxCmd->SetRange("thetaMax >= 0 && thetaMax <= 180");
    setThetaMaxCmd->SetDefaultUnit("deg");
    setThetaMaxCmd->AvailableForStates(G4State_PreInit, G4State_Idle);

    setPhiMinCmd = new G4UIcmdWithADoubleAndUnit("/set/phiMin", this);
    setPhiMinCmd->SetGuidance("Set minimum phi for generated particles");
    setPhiMinCmd->SetParameterName("phiMin", false);
    setPhiMinCmd->SetRange("phiMin >= -180 && phiMin <= 180");
    setPhiMinCmd->SetDefaultUnit("deg");
    setPhiMinCmd->AvailableForStates(G4State_PreInit, G4State_Idle);

    setPhiMaxCmd = new G4UIcmdWithADoubleAndUnit("/set/phiMax", this);
    setPhiMaxCmd->SetGuidance("Set maximum phi for generated particles");
    setPhiMaxCmd->SetParameterName("phiMax", false);
    setPhiMaxCmd->SetRange("phiMax >= -180 && phiMax <= 180");
    setPhiMaxCmd->SetDefaultUnit("deg");
    setPhiMaxCmd->AvailableForStates(G4State_PreInit, G4State_Idle); 
}
void PrimaryGeneratorMessenger::SetNewValue(G4UIcommand* command, G4String newValues)
{
    if (command == setGunModeCmd) {
        int mode = setGunModeCmd->GetNewIntValue(newValues);
        globalSettings->gunMode = mode;
        G4cout << "Gun mode set to " << mode << G4endl;
    }else if(command == setThetaMinCmd) {
        double thetaMin = setThetaMinCmd->GetNewDoubleValue(newValues);
        globalSettings->thetaMin = thetaMin;
        G4cout << "Theta min set to " << thetaMin/deg << " deg" << G4endl;
    }else if(command == setThetaMaxCmd) {
        double thetaMax = setThetaMaxCmd->GetNewDoubleValue(newValues);
        globalSettings->thetaMax = thetaMax;
        G4cout << "Theta max set to " << thetaMax/deg << " deg" << G4endl;
    }else if(command == setPhiMinCmd) {
        double phiMin = setPhiMinCmd->GetNewDoubleValue(newValues);
        globalSettings->phiMin = phiMin;
        G4cout << "Phi min set to " << phiMin/deg << " deg" << G4endl;
    }else if(command == setPhiMaxCmd) {
        double phiMax = setPhiMaxCmd->GetNewDoubleValue(newValues);
        globalSettings->phiMax = phiMax;
        G4cout << "Phi max set to " << phiMax/deg << " deg" << G4endl;
    }
}
void PrimaryGeneratorMessenger::SetUIMan(G4UImanager* ui) {
    uiMan = ui;
} 
PrimaryGeneratorMessenger::~PrimaryGeneratorMessenger()
{
}
