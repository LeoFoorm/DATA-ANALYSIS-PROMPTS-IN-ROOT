#include <fstream>
#include <string>
#include <iostream>
#include <vector>

#include "TFile.h"
#include "TTree.h"
#include "TH1D.h"
#include "TCanvas.h"
#include "TGraph.h"
#include "TLegend.h"
#include "TAxis.h"
#include "TH2.h"
#include "TStyle.h"

#include <sstream>
#include <map>
using namespace std;

void Prueba()
{
 
    //abre los archivos

    TFile *file = TFile::Open("Output0_t0.root", "READ"); 
   
    
    
    TTree *tree = (TTree *)file->Get("Edep");

    


     
    tree->SetMarkerSize(0.5);
   tree->SetMarkerStyle(20);
    tree->SetMarkerColor(kBlue);
    tree->Draw("Total_Energy_Deposition:Particle_Momentum_GeV");
    

    Double_t particleMomentum = 0.0; 
    int Hit_passing_through_both_bars = 0;
    Double_t angle = 0.0;
    int total_detected_gammas = 0.0;
    Double_t total_generated_gammas = 0.0;
    Double_t total_energy_deposition = 0.0;


    // Vincula las ramas a las variables previamente definidas
    tree->SetBranchAddress("Particle_Momentum_GeV", &particleMomentum);  
    tree->SetBranchAddress("HIT_particle_passed_both_layers", &Hit_passing_through_both_bars);
    tree->SetBranchAddress("angle",&angle);
    tree->SetBranchAddress("Total_Photons_Detected", &total_detected_gammas);
    tree->SetBranchAddress("Total_Photons_Generated", &total_generated_gammas);
    tree->SetBranchAddress("Total_Energy_Deposition", & total_energy_deposition);



    // Vectores y estructuras para almacenar resultados
    vector<int> momentumCounts(20, 0);                
    vector<int> HitCounts(20, 0);

    vector<int>HitCounts_angle(20,0);
    vector<int> anglesCounts(20,0);

    vector <int>GammaSum(20, 0);  
    vector<double_t> PhotonAverage(20, 0.0);   

    vector<double_t>GammaGeneratedSum(20, 0);  
    vector<double_t> GeneratedPhotonAverage(20, 0.0); 

    vector<double_t>Sum_Edep(20,0.0);
    vector<double_t>Average_Edep(20,0.0);
   

    // Recorre los evento
    Long64_t nEntries = tree->GetEntries();



    for (Long64_t i = 0; i < nEntries; ++i) {

        tree->GetEntry(i);

        // Identifica el rango del momento
        int momentumRange = static_cast<int>(particleMomentum / 0.5);

        if (momentumRange >= 0 && momentumRange < 20) {

            momentumCounts[momentumRange]++;

            GammaSum[momentumRange] += total_detected_gammas;

            GammaGeneratedSum[momentumRange] += total_generated_gammas;

             Sum_Edep[momentumRange] += total_energy_deposition;
        }else {
            continue; 
        }

        //hits por rango de momento
        if(momentumRange >= 0 && momentumRange <20 && Hit_passing_through_both_bars == 1){
            HitCounts[momentumRange]++;
        }


        //..................................................................................................
        //Indentifica rangos de angulo
        int AngleRange = static_cast<int>(angle/0.50625);

        if(AngleRange >=0 && AngleRange < 20){

            anglesCounts[AngleRange]++;
        }else {continue;}


        //hits cpor rangos de angulo
        if(AngleRange >=0 && AngleRange < 20 && Hit_passing_through_both_bars == 1){
            HitCounts_angle[AngleRange]++;
        }
    }

cout << "----------- AVERAGE EDEP -----------"<<endl;
cout << "" << endl;

       for (size_t i = 0; i < Sum_Edep.size(); ++i) {
        if(momentumCounts[i] > 0){
        Average_Edep[i] = static_cast<double>(Sum_Edep[i]) / momentumCounts[i];

        cout << "Rango " << i + 1  << "  "<< Average_Edep[i] << " Edep promedio por rango "  << endl;
        } 
    }
cout << "\n"<< endl;

}

