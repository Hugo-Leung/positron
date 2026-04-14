#pragma once
#include "G4VUserActionInitialization.hh"
#include "G4UserRunAction.hh"
#include "G4UserEventAction.hh"
#include "G4UserSteppingAction.hh"

class DetectorConstruction;

class RunAction : public G4UserRunAction {
public:
  RunAction();
  ~RunAction() override = default;
  void BeginOfRunAction(const G4Run*) override;
  void EndOfRunAction(const G4Run*) override;

private:
  void BookAnalysis(); // create ROOT ntuples
};

class EventAction : public G4UserEventAction {
public:
  EventAction();
  ~EventAction() override = default;
  void BeginOfEventAction(const G4Event*) override;
  void EndOfEventAction(const G4Event*) override;
};

class SteppingAction : public G4UserSteppingAction {
public:
  SteppingAction(const DetectorConstruction* det);
  ~SteppingAction() override = default;
  void UserSteppingAction(const G4Step* step) override;
private:
  const DetectorConstruction* fDet = nullptr;
};

class ActionInitialization : public G4VUserActionInitialization {
public:
  ActionInitialization(const DetectorConstruction* det);
  ~ActionInitialization() override = default;
  void Build() const override;
private:
  const DetectorConstruction* fDet = nullptr;
};
