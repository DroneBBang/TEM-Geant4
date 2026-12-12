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
/// \file PrimaryGeneratorAction.cc
/// \brief Implementation of the PrimaryGeneratorAction class
//
//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

#include "PrimaryGeneratorAction.hh"
#include "DetectorConstruction.hh"
#include "G4Event.hh"
#include "G4Electron.hh"
#include "G4SingleParticleSource.hh"
#include "G4SPSAngDistribution.hh"
#include "G4SPSEneDistribution.hh"
#include "G4SPSPosDistribution.hh"
#include "G4ThreeVector.hh"

#include <mutex>

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

PrimaryGeneratorAction::PrimaryGeneratorAction()
    : fGPS(new G4GeneralParticleSource())
{
    // GPS shares its distribution data between workers. Set the defaults once
    // so later worker initialization leaves /gps/ macro overrides intact.
    static std::once_flag configureGPS;
    std::call_once(configureGPS, [this] {
        const DetectorConstruction::SourceParameters& parameters = DetectorConstruction::GetSourceParameters();
        G4SingleParticleSource* source = fGPS->GetCurrentSource();
        fGPS->SetParticleDefinition(G4Electron::Definition());
        G4SPSPosDistribution* position = source->GetPosDist();
        position->SetPosDisType("Point");
        position->SetCentreCoords(G4ThreeVector(0., 0., parameters.z));
        G4SPSAngDistribution* angle = source->GetAngDist();
        angle->SetAngDistType("iso");  // Uniform in solid angle around -z.
        angle->SetMinTheta(0.);
        angle->SetMaxTheta(parameters.coneHalfAngle);
        G4SPSEneDistribution* energy = source->GetEneDist();
        energy->SetEnergyDisType("Mono");
        energy->SetMonoEnergy(parameters.kineticEnergy);
    });
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

PrimaryGeneratorAction::~PrimaryGeneratorAction()
{
    delete fGPS;
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void PrimaryGeneratorAction::GeneratePrimaries(G4Event* anEvent)
{

    fGPS->GeneratePrimaryVertex(anEvent);

}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

