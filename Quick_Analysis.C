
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

void Quick_Analysis()
{
//add your ROOT files

    TFile *file = TFile::Open("NoAngle_NoAbs_more_events.root", "READ"); 
    //TFile *file2 = TFile::Open("noangle_noabs.root", "READ"); 


    TTree *tree = (TTree *)file->Get("Edep");
    //TTree *tree2 = (TTree *)file2->Get("Edep");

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
    tree->SetBranchAddress("Total_Energy_Deposition", &total_energy_deposition);



// ========================================================================================================
                                                            // 
TCanvas* canva_1 = new TCanvas("Momentum vs Edep for Muons with Absorber",                               //
                                        "Transverse Momentum [GeV/c] vs Total Energy Deposition [MeV] with Absorber for Muons", 
                                        1600, 1200);

// Create a TGraph to plot the points
TGraph* graph_1 = new TGraph();

// Set the marker style as requested
graph_1->SetMarkerStyle(20);
graph_1->SetMarkerColor(kBlue);
graph_1->SetMarkerSize(0.5);


// Counter for points in the graph
Int_t nPoints = 0;

// Loop over entries and fill the graph
Long64_t nEntries = tree->GetEntries();
for (Long64_t i = 0; i < nEntries; i++) {
    tree->GetEntry(i);
    
    // Apply your cuts: momentum >= 0.05 and energy > 0  && total_energy_deposition > 0
    if (particleMomentum >= 0 ) {
        graph_1->SetPoint(nPoints, particleMomentum, total_energy_deposition);
        nPoints++;
    }
}
// Draw the graph
graph_1->Draw("AP");  // "A" for axis, "P" for points

// Set titles                                                                           //
graph_1->SetTitle("Transverse Momentum [GeV/c] vs Total Energy Deposition [MeV] without absorber Muons");
graph_1->GetXaxis()->SetTitle("Particle Momentum [GeV/c]");
graph_1->GetYaxis()->SetTitle("Total Energy Deposition [MeV]");

// Set axis ranges if needed
graph_1->GetXaxis()->SetRangeUser(0.07, 10);  // Start from 0.05 GeV
graph_1->GetYaxis()->SetRangeUser(0.001, 20); // Start just above 0 MeV

canva_1->SetGrid();
canva_1->Update();
canva_1->Draw();


// ========================================================================================================

/*int hit = 0;
Double_t coor_x_a = 0.0;
Double_t coor_z_a = 0.0;
Double_t coor_x_b = 0.0;
Double_t coor_z_b = 0.0;


tree->SetBranchAddress("HIT",&hit);
tree->SetBranchAddress("Position_x_Detected_On_Layer_A", &coor_x_a);
tree->SetBranchAddress("Position_z_Detected_On_Layer_A", &coor_z_a);
tree->SetBranchAddress("Position_x_Detected_On_Layer_B", &coor_x_b);
tree->SetBranchAddress("Position_z_Detected_On_Layer_B", &coor_z_b);

//--------------------------------------------------- HITS   -------------------------------------------------
TCanvas *Hit1 = new TCanvas("Hit1", "Hits on the plastic scintillators (2GeV/c)", 1600, 1200);
TH1D *hit1 = new TH1D("hit1", "Hits on the five plastic scintillators (2GeV/c)", 2, 0,2);
hit1->SetLineColor(kGreen);
hit1->SetFillColor(kGreen);
hit1->SetFillStyle(3001);

Long64_t nEntries_1 = tree->GetEntries();

double_t counter_hits = 0;


    for (Long64_t i = 0; i < nEntries_1; ++i) {
       tree->GetEntry(i);
       hit1->Fill(hit); 

        counter_hits += hit; 
       
    }
    cout<<"TOTAL HITS: "<< counter_hits <<endl;

hit1->GetXaxis()->SetTitle("Hit");
hit1->GetYaxis()->SetTitle("Entries");

hit1->Draw("HIST");

Hit1->SetGrid();
Hit1->Update();
//--------------------------------------------------- ACEPTANCE -------------------------------------------------

 TCanvas *XZ_1 = new TCanvas("position_x_z_1","Position XZ for muons with p_T 2GeV/c", 1700, 1300);
    //TCanvas *XZB_1 = new TCanvas("position_x_z_B_1","Position XZ on Layer B", 1600, 1200);
    XZ_1->SetGrid();

    TH2D *xza1 = new TH2D("xza1","Position XZ on Layer A and B by particles with p_T 2 GeV/c",500,-55,55,500,-55,55 );
    TH2D *xzb1 = new TH2D("xzb1","Position XZ on Layer B and A by particles with p_T 2 GeV/c",500,-55,55,500,-55,55 );

    tree->Draw("Position_x_Detected_On_Layer_A:Position_z_Detected_On_Layer_A >> xza1", "", "COLZ");
    tree->Draw("Position_x_Detected_On_Layer_B:Position_z_Detected_On_Layer_B >> xzb1", "", "COLZ");*/

    //Long64_t n_Entries = tree->GetEntries();
    /*for(Long64_t i = 0; i < n_Entries; ++i){

        if (coor_x_a != 0.0 && coor_z_a != 0.0) {
            xza1->Fill(coor_z_a, coor_x_a); // Fill Layer A histogram
        }
        if (coor_x_b != 0.0 && coor_z_b != 0.0) {
            xzb1->Fill(coor_z_b, coor_x_b); // Fill Layer B histogram
        }
    }*/
    
    //xza1->SetStats(0);
    //xzb1->SetStats(0);




    /*xzb1->GetXaxis()->SetTitle("position on Z [cm]");
    xzb1->GetYaxis()->SetTitle("position on X [cm]");

    xzb1->Draw("COLZ");
    xza1->Draw("SAME COLZ");
    
   

    TLine* a0 = new TLine (-55, 5, 55, 5);
    TLine* a01 = new TLine (-55, 0, 55, 0);
    TLine* a1 = new TLine (-55, -5, 55, -5);

    TLine* b2= new TLine (-7.5, -55, -7.5, 55);
    TLine* b23 = new TLine (-2.5, -55,- 2.5, 55);
    TLine* b34 = new TLine (2.5, -55, 2.5 ,55);
    TLine* b4 = new TLine (7.5, -55, 7.5 ,55);

    a0->SetLineColor(kBlack);
    a0->SetLineWidth(1);
    a01->SetLineColor(kBlack);
    a01->SetLineWidth(1);
    a1->SetLineColor(kBlack);
    a1->SetLineWidth(1);
    b2->SetLineColor(kBlack);
    b2->SetLineWidth(1);
    b23->SetLineColor(kBlack);
    b23->SetLineWidth(1);
    b34->SetLineColor(kBlack);
    b34->SetLineWidth(1);
    b4->SetLineColor(kBlack);
    b4->SetLineWidth(1);

    a0->Draw();
    a01->Draw();
    a1->Draw();
    b2->Draw();
    b23->Draw();
    b34->Draw();
    b4->Draw();*/
}