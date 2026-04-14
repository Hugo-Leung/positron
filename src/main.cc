#include "DetectorConstruction.hh"
#include "Actions.hh"
#include "Constants.hh"

#include "G4RunManager.hh"
#include "G4UImanager.hh"
#include "G4PhysListFactory.hh"
#include "G4VModularPhysicsList.hh"

#include "G4VisExecutive.hh"
#include "G4UIExecutive.hh"

#include <cstdlib>
#include <string>
#include <cctype>
#include <iostream>

using namespace SimConfig;

static bool isPureNumber(const char* s) {
  if (!s || *s == '\0') return false;
  for (const char* p = s; *p; ++p) if (!std::isdigit(static_cast<unsigned char>(*p))) return false;
  return true;
}

int main(int argc, char** argv) {
  std::string macroPath;
  int events = -1;
  std::string physName = "FTFP_BERT";
  int seed1 = -1, seed2 = -1;

  if (argc == 2 && isPureNumber(argv[1])) {
    events = std::atoi(argv[1]);
    macroPath = "macros/run.mac";
  } else {
    for (int i = 1; i < argc; ++i) {
      std::string arg = argv[i];
      if (arg == "--macro" && i+1 < argc) macroPath = argv[++i];
      else if (arg == "--events" && i+1 < argc && isPureNumber(argv[i+1])) events = std::atoi(argv[++i]);
      else if (arg == "--phys" && i+1 < argc) physName = argv[++i];
      else if (arg == "--seed1" && i+1 < argc && isPureNumber(argv[i+1])) seed1 = std::atoi(argv[++i]);
      else if (arg == "--seed2" && i+1 < argc && isPureNumber(argv[i+1])) seed2 = std::atoi(argv[++i]);
      else if (arg.size() > 4 && arg.substr(arg.size()-4) == ".mac" && macroPath.empty()) macroPath = arg;
      else std::cerr << "Unrecognized or incomplete option: " << arg << "\n";
    }
  }

  const bool interactive = (argc == 1) && macroPath.empty() && events < 0;
  G4UIExecutive* ui = nullptr;
  if (interactive) ui = new G4UIExecutive(argc, argv);

  auto* runManager = new G4RunManager();

  auto* det = new DetectorConstruction();
  runManager->SetUserInitialization(det);

  G4PhysListFactory factory;
  G4VModularPhysicsList* phys = factory.GetReferencePhysList(physName);
  if (!phys) { physName = "FTFP_BERT"; phys = factory.GetReferencePhysList(physName); }
  runManager->SetUserInitialization(phys);

  runManager->SetUserInitialization(new ActionInitialization(det));

  auto* visManager = new G4VisExecutive("Quiet");
  visManager->Initialize();

  auto* UImanager = G4UImanager::GetUIpointer();

  if (ui) {
    UImanager->ApplyCommand("/control/execute macros/vis.mac");
    if (seed1 >= 0 && seed2 >= 0) {
      UImanager->ApplyCommand("/random/setSeeds " + std::to_string(seed1) + " " + std::to_string(seed2));
    }
    ui->SessionStart();
    delete ui;
  } else {
    if (macroPath.empty()) macroPath = (events >= 0) ? "macros/run.mac" : "macros/run.mac";
    UImanager->ApplyCommand("/control/execute " + macroPath);
    if (seed1 >= 0 && seed2 >= 0) {
      UImanager->ApplyCommand("/random/setSeeds " + std::to_string(seed1) + " " + std::to_string(seed2));
    }
    if (events >= 0) {
      UImanager->ApplyCommand("/run/beamOn " + std::to_string(events));
    }
  }

  delete visManager;
  delete runManager;
  return 0;
}
