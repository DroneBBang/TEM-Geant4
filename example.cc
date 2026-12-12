//
// ********************************************************************
// * License and Disclaimer                                           *
// *                                                                  *
// * The  Geant4 software  is  copyright of the Copyright Holders  of *
// * the Geant4 Collaboration.  It is provided  under  the terms  and *
// * conditions of the Geant4 Software License,  included in the file *
// * LICENSE and available at  http://cern.ch/geant4/license .  These *
// * include a list of copyright holders.                             *
// *                                                                  *
// * Neither the authors of this software system, nor their employing *
// * institutes,nor the agencies providing financial support for this *
// * work  make  any representation or  warranty, express or implied, *
// * regarding  this  software system or assume any liability for its *
// * use.  Please see the license in the file  LICENSE  and URL above *
// * for the full disclaimer and the limitation of liability.         *
// *                                                                  *
// * This  code  implementation is the result of  the  scientific and *
// * technical work of the GEANT4 collaboration.                      *
// * By using,  copying,  modifying or  distributing the software (or *
// * any work based  on the software)  you  agree  to acknowledge its *
// * use  in  resulting  scientific  publications,  and indicate your *
// * acceptance of all terms of the Geant4 Software license.          *
// ********************************************************************
//
//
/// \file example.cc
/// \brief Main program of the example
//
//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......


// Basement of Geant4 codes from "13th International Geant4 Tutorial in Korea 2026 (November 30, 2026 - December 4, 2026)"
// Basic Geant4 code form : https://github.com/asytov00/examplekorea


#include "DetectorConstruction.hh"
#include "ActionInitialization.hh"

#include "G4RunManagerFactory.hh"
#include "G4UImanager.hh"
#include "FTFP_BERT.hh"

//MODIFY - add command-based scoring

#include "G4ScoringManager.hh"
#include "G4TScoreHistFiller.hh"
#include "G4VScoreColorMap.hh"
#include "G4AnalysisManager.hh"
#include "G4MagneticField.hh"

//MODIFY - add Fast Simulation Physics
//#include "G4FastSimulationPhysics.hh"

#include "G4VisExecutive.hh"
#include "G4UIExecutive.hh"

#include "G4Timer.hh"

#include <algorithm>
#include <cstdlib>
#include <stdexcept>

namespace
{
class DetectorGrayscale : public G4VScoreColorMap
{
public:
  DetectorGrayscale() : G4VScoreColorMap("temGrayscale") {}

  void GetMapColor(G4double value, G4double color[4]) override
  {
    const G4double range = GetMax() - GetMin();
    const G4double intensity = range > 0. ? std::clamp((value - GetMin())/range, 0., 1.) : 0.;
    color[0] = color[1] = color[2] = intensity;
    color[3] = 1.;
  }
};
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

int main(int argc,char** argv)
{
  // Validate the optical design and cache it before starting Geant4 or the UI.
  try {
    DetectorConstruction::GetSourceParameters();
  } catch (const std::invalid_argument& error) {
    G4cerr << "TEM design error: " << error.what() << G4endl;
    return EXIT_FAILURE;
  }

  // Get current time
  G4Timer* theTimer = new G4Timer();
  theTimer->Start();

  // Detect interactive mode (if no arguments) and define UI session
  G4UIExecutive* ui = nullptr;
  if ( argc == 1 ) { ui = new G4UIExecutive(argc, argv); }
  
  // Construct the default run manager
  auto* runManager =
    G4RunManagerFactory::CreateRunManager(G4RunManagerType::Default);

  //MODIFY - add command-based scoring

  G4ScoringManager::GetScoringManager()->RegisterScoreColorMap(new DetectorGrayscale());
  new G4TScoreHistFiller<G4AnalysisManager>();  // links scoring to G4Analysis

  // Set mandatory initialization classes
  //
  // Detector construction
  runManager->SetUserInitialization(new DetectorConstruction());

  // Physics list
  // MODIFY THE PHISICS LIST
  G4VModularPhysicsList* physicsList = new FTFP_BERT;

  // MODIFY - REPLACE PHYSICS HERE

  // MODIFY - insert Fast simulation physics
  /*
  G4FastSimulationPhysics* fastSimulationPhysics = new G4FastSimulationPhysics();
  fastSimulationPhysics->BeVerbose();
  // -- activation of fast simulation for particles having fast simulation models
  // -- attached in the mass geometry:
  // you may add any charged particles here
  //fastSimulationPhysics->ActivateFastSimulation("e-");
  fastSimulationPhysics->ActivateFastSimulation("e+");

  // -- Attach the fast simulation physics constructor to the physics list:
  physicsList->RegisterPhysics( fastSimulationPhysics );
  */

  physicsList->SetVerboseLevel(1);
  runManager->SetUserInitialization(physicsList);

  // User action initialization
  runManager->SetUserInitialization(new ActionInitialization());

  // Initialize visualization
  G4VisManager* visManager = new G4VisExecutive;
  // G4VisExecutive can take a verbosity argument - see /vis/verbose guidance.
  // G4VisManager* visManager = new G4VisExecutive("Quiet");
  visManager->Initialize();

  // Get the pointer to the User Interface manager
  G4UImanager* UImanager = G4UImanager::GetUIpointer();

  // Process macro or start UI session
  if ( ! ui ) {
    // batch mode
    G4String command = "/control/execute ";
    G4String fileName = argv[1];
    UImanager->ApplyCommand(command+fileName);
  }
  else {
    // interactive mode
    UImanager->ApplyCommand("/control/execute init_vis.mac");
    ui->SessionStart();
    delete ui;
  }

  // Job termination
  // Free the store: user actions, physics_list and detector_description are
  // owned and deleted by the run manager, so they should not be deleted
  // in the main() program !

  delete visManager;
  delete runManager;
  
  theTimer->Stop();
  G4cout << "Execution terminated" << G4endl;
  G4cout << (*theTimer) << G4endl;
  delete theTimer;
  
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo.....
