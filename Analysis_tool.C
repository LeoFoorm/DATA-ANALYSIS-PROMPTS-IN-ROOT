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

using namespace std;

void Analysis_tool()
{

TFile *file = TFile::Open("energy_scan_14.9.root", "READ"); 
TTree *tree = (TTree *)file->Get("Edep");



    Double_t p = 0.0; //particle momentum
    int Hit = 0;
    Double_t total_energy_deposition = 0.0;
    Double_t total_edep_layer_A = 0.0;
    Double_t total_edep_layer_B = 0.0;

    Double_t bar_copy_A = 0.0;
    Double_t bar_copy_B = 0.0;

    Double_t coor_x_a = 0.0;
    Double_t coor_z_a = 0.0;
    Double_t coor_x_b = 0.0;
    Double_t coor_z_b = 0.0;





    tree->SetBranchAddress("Particle_Momentum_GeV", &p); 
    tree->SetBranchAddress("HIT_particle_passed_both_layers", &Hit);

    tree->SetBranchAddress("Copy_num_Bar_Traversed_A", &bar_copy_A);
    tree->SetBranchAddress("Copy_num_Bar_Traversed_B", &bar_copy_B);

    tree->SetBranchAddress("Position_x_Detected_On_Layer_A", &coor_x_a);
    tree->SetBranchAddress("Position_z_Detected_On_Layer_A", &coor_z_a);
    tree->SetBranchAddress("Position_x_Detected_On_Layer_B", &coor_x_b);
    tree->SetBranchAddress("Position_z_Detected_On_Layer_B", &coor_z_b);

//================ TOTAL PER LAYER ==========================
    tree->SetBranchAddress("total_edep_on_A", &total_edep_layer_A);
    tree->SetBranchAddress("total_edep_on_B", &total_edep_layer_B);

//================ TOTAL  ==========================
    tree->SetBranchAddress("Total_Energy_Deposition", &total_energy_deposition);





//=======================   HIT POSITIONS    ================================   

TCanvas *XZ = new TCanvas("position_x_z","Position XZ for muons in the Module", 1700, 1300);
    //XZ->SetGrid();

    TH2D *xza1 = new TH2D("xza1","Position XZ on Layers by muons with absorber",500,-51,51,500,-51,51 );
    TH2D *xzb1 = new TH2D("xzb1","Position XZ on Layers by muons with absorber",500,-51,51,500,-51,51 );

                                                                                    
    tree->Draw("Position_z_Detected_On_Layer_A:Position_x_Detected_On_Layer_A>> xza1", "", "COLZ");
    tree->Draw("Position_z_Detected_On_Layer_B:Position_x_Detected_On_Layer_B>> xzb1", "", "COLZ");
    
    xza1->SetStats(0);
    xzb1->SetStats(0);

 
    xzb1->GetXaxis()->SetTitle("position X [cm]");
    xzb1->GetYaxis()->SetTitle("position Z [cm]");

    xzb1->Draw("COLZ");
    xza1->Draw("SAME COLZ");
    

    std::vector<TLine*> lines;
    std::vector<TLine*> hlines;

   // Coordenadas X de las líneas
std::vector<double> x_positions = {
    -26.86, -21.758, -21.458, -16.356, -16.056,
    -10.954, -10.654, -5.552, -5.252, -0.15,
     0.15,  5.252,  5.552, 10.654, 10.954,
    16.056, 16.356, 21.458, 21.758, 26.86
};

// Crear y dibujar líneas verticales
for (double x : x_positions) {
    TLine *line = new TLine(x, -50, x, 50); // (x1, y1, x2, y2)
    line->SetLineColor(kBlack);   // color opcional
    line->SetLineWidth(2);      // grosor opcional
    line->Draw("SAME");         // MUY IMPORTANTE: SAME
    
    lines.push_back(line);

}


// Crear y dibujar líneas verticales
for (double y : x_positions) {
    TLine *line = new TLine(-50, y, 50, y); // (x1, y1, x2, y2)
    line->SetLineColor(kBlack);   // color opcional
    line->SetLineWidth(2);      // grosor opcional
    line->Draw("SAME");         // MUY IMPORTANTE: SAME
    
    lines.push_back(line);

}
}