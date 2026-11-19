#pragma once

#include "PrimaryGeneratorAction.hh"

#include "G4UImessenger.hh"
#include "G4UIdirectory.hh"
#include "G4UImanager.hh"
#include "G4UIcmdWithAString.hh"
#include "G4UIcmdWithADoubleAndUnit.hh"
#include "G4UIcmdWithADouble.hh"
#include "G4UIcmdWithAnInteger.hh"
#include "G4UIcmdWithABool.hh"
#include "G4UIcmdWithoutParameter.hh"

class PrimaryGeneratorAction;
class OutputManager;
class G4UIcmdWithAString;
class G4UIcmdWithAnInteger;
class G4UIcmdWithADoubleAndUnit;
class G4UIcmdWithADouble;
class G4UIcmdWithABool;
class G4UIcmdWithoutParameter;

class PrimaryGeneratorMessenger: public G4UImessenger
{
public:
   PrimaryGeneratorMessenger(PrimaryGeneratorAction*);
   ~PrimaryGeneratorMessenger();

   void SetNewValue(G4UIcommand*, G4String);
   void SetUIMan(G4UImanager*);
private:
   PrimaryGeneratorAction* const myPrimaryGeneratorAction;
   G4UImanager* uiMan;

   G4UIdirectory* setGenDir;
   G4UIcmdWithAnInteger* setGunModeCmd;
   G4UIcmdWithADoubleAndUnit* setThetaMinCmd;
   G4UIcmdWithADoubleAndUnit* setThetaMaxCmd;
   G4UIcmdWithADoubleAndUnit* setPhiMinCmd;
   G4UIcmdWithADoubleAndUnit* setPhiMaxCmd;
};
