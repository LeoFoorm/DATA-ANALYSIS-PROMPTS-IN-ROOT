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

void sec_mu_20Gap_analysis()
{

 TFile *file = TFile::Open("mu_Abs70_Gap20_Angle_3F_.root", "READ");

 TTree *tree = (TTree *)file->Get("Edep");
 TTree *tree2 = (TTree *)file->Get("Edep_2");

//--------------------------------------------------------------------

//------------- Define variables in order to associate them with branchess from the TTree -------------

    Double_t particleMomentum = 0.0; 

    int Hit = 0;

    Double_t bar_copy_A = 0.0;
    Double_t bar_copy_B = 0.0;

    Double_t coor_x_a = 0.0;
    Double_t coor_z_a = 0.0;
    Double_t coor_x_b = 0.0;
    Double_t coor_z_b = 0.0;

    Double_t angle_a = 0.0;
    Double_t angle_b = 0.0;


    Double_t total_energy_deposition = 0.0;
    Double_t total_dEdx = 0.0;
    int total_detected_gammas = 0.0;
    Double_t total_generated_gammas = 0.0;
   

    Double_t total_edep_layer_A = 0.0;
    Double_t total_edep_layer_B = 0.0;

    Double_t total_dEdx_layer_A = 0.0;
    Double_t total_dEdx_layer_B = 0.0;

    Double_t total_detected_photons_layer_A = 0.0;
    Double_t total_detected_photons_layer_B = 0.0;

    Double_t total_generated_photons_layer_A = 0.0;
    Double_t total_generated_photons_layer_B = 0.0;

    
   Double_t p_t = 0.0;
   Double_t edep_abs = 0.0;
   
   Double_t total_edep_sec = 0.0;
   Double_t total_edep_sec_A = 0.0;
   Double_t total_edep_sec_B = 0.0;
   
   int DET_PHOT = 0.0;
   //TBranch *det_photon;
   Double_t total_det_pho_A = 0.0;
   Double_t total_det_pho_B = 0.0;
   
   Double_t total_gen_pho = 0.0;
   Double_t total_gen_pho_A = 0.0;
   Double_t total_gen_pho_B = 0.0;
   
   Double_t bar_id_sec_A = 0.0;
   Double_t bar_id_sec_B = 0.0;
   
    Double_t sec_coor_x_a = 0.0;
    Double_t sec_coor_z_a = 0.0;
    Double_t sec_coor_x_b = 0.0;
    Double_t sec_coor_z_b = 0.0;
    
    string name_sec_A;
    string name_sec_B;

//------------- Link the variables with branchess  -------------

    tree->SetBranchAddress("Particle_Momentum_GeV", &particleMomentum); 
    tree->SetBranchAddress("HIT_particle_passed_both_layers", &Hit);

    tree->SetBranchAddress("Copy_num_Bar_Traversed_A", &bar_copy_A);
    tree->SetBranchAddress("Copy_num_Bar_Traversed_B", &bar_copy_B);


    tree->SetBranchAddress("Position_x_Detected_On_Layer_A", &coor_x_a);
    tree->SetBranchAddress("Position_z_Detected_On_Layer_A", &coor_z_a);
    tree->SetBranchAddress("Position_x_Detected_On_Layer_B", &coor_x_b);
    tree->SetBranchAddress("Position_z_Detected_On_Layer_B", &coor_z_b);

    tree->SetBranchAddress("Angle_respect_y_A", &angle_a);                 // angle respect to Y axis   
    tree->SetBranchAddress("Angle_respect_y_B", &angle_b);

//================ TOTAL PER LAYER ==========================
    tree->SetBranchAddress("total_edep_on_A", &total_edep_layer_A);
    tree->SetBranchAddress("total_edep_on_B", &total_edep_layer_B);

    tree->SetBranchAddress("Total_dEdx_A", &total_dEdx_layer_A);
    tree->SetBranchAddress("Total_dEdx_B", &total_dEdx_layer_B);

    tree->SetBranchAddress("Total_Detected_Photons_A", &total_detected_photons_layer_A);
    tree->SetBranchAddress("Total_Detected_Photons_B", &total_detected_photons_layer_B);

    tree->SetBranchAddress("Total_Generated_Photons_A", &total_generated_photons_layer_A);
    tree->SetBranchAddress("Total_Generated_Photons_B", &total_generated_photons_layer_B);


//================ TOTAL  ==========================
    tree->SetBranchAddress("Total_Energy_Deposition", &total_energy_deposition);
    tree->SetBranchAddress("Total_dEdx", &total_dEdx);
    tree->SetBranchAddress("Total_Photons_Detected", &total_detected_gammas);
    tree->SetBranchAddress("Total_Photons_Generated", &total_generated_gammas);


    tree->SetBranchAddress("P_t", &p_t);
    tree->SetBranchAddress("Total_Energy_Deposit_Absorber", &edep_abs);
    tree->SetBranchAddress("total_edep_sec_aprticles", &total_edep_sec);
    tree->SetBranchAddress("Total_Edep_A_sec", &total_edep_sec_A);
    tree->SetBranchAddress("Total_Edep_B_sec", &total_edep_sec_B);
    
    tree->SetBranchAddress("Total_Detected_Photons_A_sec", &total_det_pho_A);
    tree->SetBranchAddress("Total_Detected_Photons_B_sec", &total_det_pho_B);  
    
    tree->SetBranchAddress("Total_Photons_Detected_sec", &DET_PHOT);

    tree->SetBranchAddress("Total_Photons_Generated_sec", &total_gen_pho);
    tree->SetBranchAddress("Total_Generated_Photons_A_sec", &total_gen_pho_A);
    tree->SetBranchAddress("Total_Generated_Photons_B_sec", &total_gen_pho_B);
    
    tree2->SetBranchAddress("Copy_num_Bar_Traversed_A_s", &bar_id_sec_A);
    tree2->SetBranchAddress("Copy_num_Bar_Traversed_B_s", &bar_id_sec_B);
    tree2->SetBranchAddress("Position_x_Detected_On_Layer_A_s",  &sec_coor_x_a);
    tree2->SetBranchAddress("Position_z_Detected_On_Layer_A_s",  &sec_coor_z_a);
    tree2->SetBranchAddress("Position_x_Detected_On_Layer_B_s",  &sec_coor_x_b);
    tree2->SetBranchAddress("Position_z_Detected_On_Layer_B_s",  &sec_coor_z_b);

    //tree2->SetBranchAddress("PARTICLE_NAME_ON_A_s",  &name_sec_A);
    //tree2->SetBranchAddress("PARTICLE_NAME_ON_B_s",  &name_sec_B);


//===========================================
Long64_t nEntries = tree->GetEntries(); 
Long64_t nEntries_2 = tree2->GetEntries();
//===========================================



// (1)                                              p_t VS Total Energy Loss in Absorber(TH2D) 


TCanvas* canva_bethe_mu_si = new TCanvas("canva_2", "Transverse Momentum [GeV] vs Total Energy Deposition in Absorber [MeV] Absorber 70 cm - Gap 20 cm - for Muons", 1600, 1200);
TH2D *edepmuon_abs = new TH2D("edepmuon_abs", "Muons Transverse Momentun [GeV] vs Total Deposited Energy in Absorber [MeV] - Absorber 70 cm - Gap 20 cm - for Muons",200, 0.1, 2.5, 200, 0, 840);
tree->Draw("Total_Energy_Deposit_Absorber:P_t>>edepmuon_abs", "Total_Energy_Deposit_Absorber > 0","COLZ");

edepmuon_abs->SetTitle("Momento transverso de particulas [GeV/c] vs Energia total depositada en Absorbedor [MeV] Absorber 70 cm - Gap 20 cm - 3 Fibras  Muones");
edepmuon_abs->GetXaxis()->SetTitle("Momento transverso de particulas [GeV/c]");
edepmuon_abs->GetYaxis()->SetTitle("Energia total depositada [MeV]");

canva_bethe_mu_si->SetGrid();
edepmuon_abs->Draw("COLZ");
canva_bethe_mu_si->Update();
canva_bethe_mu_si->Update();
canva_bethe_mu_si->Draw();






//================================================  EFFICIENCY with HITS  ========================================================


vector<int> momentumCounts(20, 0);                
vector<int> HitCounts(20, 0);

std::vector<double> momentumEdges = { 0.10, 0.22, 0.34, 0.46, 0.58, 0.7, 0.82, 0.94, 1.06, 1.18, 1.30, 1.42, 1.54, 1.66, 1.78, 1.9, 2.02, 2.14, 2.26, 2.38, 2.50};


for (Long64_t i = 0; i < nEntries; ++i) {

    tree->GetEntry(i);
    int momentumRange = -1;


     for (int j = 0; j < 20; ++j) {
        if (p_t >= momentumEdges[j] && p_t < momentumEdges[j+1]) {
            momentumRange = j;
            break;
            }
        }
        momentumCounts[momentumRange]++;
    

    if(Hit == 1){
        HitCounts[momentumRange]++;
    }
}
//===========================================
    vector<Double_t> xValues;           //===
//===========================================
    vector<Double_t> yValues;


    for (size_t i = 0; i < HitCounts.size(); ++i) {
        Double_t momento = (i * 0.12) + 0.1 ;
        xValues.push_back(momento);
    }
/*cout << "###################\n"<< endl;
//tree->Print();
//PARA IMPRIMIR UNA RAMA Y VERIFICAR QUE TIENE INOFMRACIÓN, en este caso para fotones detectados por secundarias
for (Long64_t i = 0; i < nEntries && i < 1000; i++) {
    tree->GetEntry(i);
    cout << "Entry " << i << " → Total_Photons_Detected_sec = " << DET_PHOT << endl;
}
cout << "###################\n"<< endl;*/




//  ================================================  MEAN ENERGY  ========================================================
 vector<Double_t> edep(20, 0); 
 vector<Double_t> edep_A(20, 0);
 vector<Double_t> edep_B(20, 0);

 for (Long64_t i = 0; i < nEntries; ++i) {

    tree->GetEntry(i);
    int momentumRange = -1;

    for (int j = 0; j < 20; ++j) {
        if (p_t >= momentumEdges[j] && p_t < momentumEdges[j+1]) {
            momentumRange = j;
            break;
            }
        }
        edep[momentumRange]+= total_edep_sec; 
        edep_A[momentumRange] += total_edep_sec_A;
        edep_B[momentumRange] += total_edep_sec_B;
    }

vector<Double_t> yValues_mean_energy;



cout << "Promedio de energía en SECUNDARIAS por momento transverso: \n" << endl;

for (int i = 0; i < 20; ++i) {
        double avgEnergy = (HitCounts[i] > 0) ? edep[i] / HitCounts[i] : 0.0;
        yValues_mean_energy.push_back(avgEnergy);
         
         cout << "Rango " << i + 1 << " (" << (i * 0.12) + 0.1 << " GeV/c - " << ((i + 1) * 0.12) + 0.1
             << " GeV/c):     " << HitCounts[i] << " hits,        " << edep[i] << "  suma de energia depositada. " 
             << "       Promedio:     " << avgEnergy << " MeV " << endl; 
    }
cout << "\n"<< endl; 
//------------------------------------------------------------------------------------------------------------------
vector<Double_t> yValues_mean_energy_A;
for (int i = 0; i < 20; ++i) {
        double avgEnergy_A = (HitCounts[i] > 0) ? edep_A[i] / HitCounts[i] : 0.0;
        yValues_mean_energy_A.push_back(avgEnergy_A);
         
         cout << "Rango " << i + 1 << " (" << (i * 0.12) + 0.1 << " GeV/c - " << ((i + 1) * 0.12) + 0.1
             << " GeV/c):     " << HitCounts[i] << " hits,        " << edep_A[i] << "  suma de energia depositada en A. " 
             << "       Promedio:     " << avgEnergy_A << " MeV " << endl; 
    }
cout << "\n"<< endl; 

//------------------------------------------------------------------------------------------------------------------
vector<Double_t> yValues_mean_energy_B;
for (int i = 0; i < 20; ++i) {
        double avgEnergy_B = (HitCounts[i] > 0) ? edep_B[i] / HitCounts[i] : 0.0;
        yValues_mean_energy_B.push_back(avgEnergy_B);
        
         
         cout << "Rango " << i + 1 << " (" << (i * 0.12) + 0.1 << " GeV/c - " << ((i + 1) * 0.12) + 0.1
             << " GeV/c):     " << HitCounts[i] << " hits,        " << edep_B[i] << "  suma de energia depositada en B. " 
             << "       Promedio:     " << avgEnergy_B << " MeV " << endl; 
    }
cout << "\n"<< endl; 

// (4) ...................................|  MEAN ENERGY PLOTS  |...................................

// AMBAS CAPAS

TCanvas* canvas_8 = new TCanvas("average_edep_canvas_8", "Average Energy Loss vs Transverse Momentum for muons with absorber", 1600, 1200);
    TGraph* graph_8 = new TGraph(xValues.size(), &xValues[0], &yValues_mean_energy[0]);
    graph_8->SetTitle("Momento transverso vs Energia depositada promedio por secundarias - Absorbedor 70 cm - Gap 20 cm - 3 Fibras Muones");
    graph_8->SetMarkerStyle(22);
    graph_8->SetMarkerColor(kBlue-2); 
    graph_8->SetMarkerSize(2.5);
    graph_8->GetXaxis()->SetTitle("Momento transverso [GeV/c]");
  
    graph_8->GetYaxis()->SetTitle("Energia depositada promedio por secundarias [MeV]");

    graph_8->Draw("AP");

    // Añadir leyenda
    TLegend* legend_8 = new TLegend(0.7, 0.7, 0.9, 0.9);
    legend_8->AddEntry(graph_8, "gap: 20 cm", "lp");
    legend_8->Draw();

    canvas_8->SetGrid();
    canvas_8->Update();



// (5) Capa A
    TCanvas* canvas_9 = new TCanvas("average_edep_canvas_9", "Average Energy Loss vs Transverse Momentum for muons with absorber in Layer A", 1600, 1200);
    TGraph* graph_9 = new TGraph(xValues.size(), &xValues[0], &yValues_mean_energy_A[0]);
    graph_9->SetTitle("Momento transverso vs Energia depositada promedio por secundarias en A- Absorbedor 70 cm - Gap 20 cm - 3 Fibras Muones");
    graph_9->SetMarkerStyle(22);
    graph_9->SetMarkerColor(kRed+2); 
    graph_9->SetMarkerSize(1.5);
    graph_9->GetXaxis()->SetTitle("Momento transverso [GeV/c]");
  
    graph_9->GetYaxis()->SetTitle("Energia depositada promedio por secundarias  en A [MeV]");

    graph_9->Draw("AP");


    // Añadir leyenda
    TLegend* legend_9 = new TLegend(0.7, 0.7, 0.9, 0.9);
    legend_9->AddEntry(graph_9, "gap: 20 cm", "lp");

    legend_9->Draw();

    canvas_9->SetGrid();
    canvas_9->Update();


// (6) Capa B
TCanvas* canvas_10 = new TCanvas("average_edep_canvas_10", "Average Energy Loss vs Transverse Momentum for muons with absorber  in Layer B", 1600, 1200);
    TGraph* graph_10 = new TGraph(xValues.size(), &xValues[0], &yValues_mean_energy_B[0]);
    graph_10->SetTitle("Momento transverso vs Energia depositada promedio por secundarias en B- Absorbedor 70 cm - Gap 20 cm - 3 Fibras Muones");
    graph_10->SetMarkerStyle(22);
    graph_10->SetMarkerColor(kViolet-6); 
    graph_10->SetMarkerSize(1.5);
    graph_10->GetXaxis()->SetTitle("Momento transverso [GeV/c]");
  
    graph_10->GetYaxis()->SetTitle("Energia depositada promedio por secundarias  en B [MeV]");

    graph_10->Draw("AP");


    // Añadir leyenda
    TLegend* legend_10 = new TLegend(0.7, 0.7, 0.9, 0.9);
    legend_10->AddEntry(graph_10, "gap: 20 cm", "lp");
    legend_10->Draw();

    canvas_10->SetGrid();
    canvas_10->Update();




// (7) ===================================================== TOTAL DETECTED PHOTONS  ======================================================
//both layers 

TCanvas *canvas_11 = new TCanvas("canvas_11", "Histogram Total Detected Photons for Muons with absorber", 1600, 1200);
TH1D *photons_detected = new TH1D("detected_photons_sec", "Total detected photons for muons with absorber", 97, 0,5200);

photons_detected->SetLineColor(kGreen);
photons_detected->SetFillColor(kGreen);
photons_detected->SetFillStyle(3001);



for (Long64_t i = 0; i < nEntries; ++i) {
    tree->GetEntry(i);
    if (DET_PHOT > 0 ){
    photons_detected->Fill(DET_PHOT);  
    }  
}

photons_detected->SetTitle("Fotones detectados por ambas capas por secundarias - Absorbedor 70 cm - Gap 20 cm - 3 Fibras Muones");
photons_detected->GetXaxis()->SetTitle("Fotones detectados");
photons_detected->GetYaxis()->SetTitle("Entradas");

photons_detected->Draw("HIST");

// Cálculo del promedio y desviación estándar
    double mean_det = photons_detected->GetMean();
    double stddev_det = photons_detected->GetStdDev();

    // Líneas verticales
    double yMax_det = photons_detected->GetMaximum();
    TLine *line_mean_det = new TLine(mean_det, 0, mean_det, yMax_det);
    line_mean_det->SetLineColor(kBlue);
    line_mean_det->SetLineWidth(2);
    line_mean_det->SetLineStyle(2);
    line_mean_det->Draw("same");

    // 1 sigma
    TLine *line_m1_det = new TLine(mean_det - stddev_det, 0, mean_det - stddev_det, yMax_det);
    TLine *line_p1_det = new TLine(mean_det + stddev_det, 0, mean_det + stddev_det, yMax_det);
    line_m1_det->SetLineColor(kGreen+2);
    line_p1_det->SetLineColor(kGreen+2);
    line_m1_det->SetLineWidth(2);
    line_p1_det->SetLineWidth(2);
    line_m1_det->SetLineStyle(2);
    line_p1_det->SetLineStyle(2);
    line_m1_det->Draw("same");
    line_p1_det->Draw("same");

    // 2 sigma
    TLine *line_m2_det = new TLine(mean_det - 2*stddev_det, 0, mean_det - 2*stddev_det, yMax_det);
    TLine *line_p2_det = new TLine(mean_det + 2*stddev_det, 0, mean_det + 2*stddev_det, yMax_det);
    line_m2_det->SetLineColor(kOrange+7);
    line_p2_det->SetLineColor(kOrange+7);
    line_m2_det->SetLineWidth(2);
    line_p2_det->SetLineWidth(2);
    line_m2_det->SetLineStyle(2);
    line_p2_det->SetLineStyle(2);
    line_m2_det->Draw("same");
    line_p2_det->Draw("same");

    // Entradas dentro de ±1σ y ±2σ
    int totalEntries_det = photons_detected->GetEntries();
    int entries_1sigma_det = photons_detected->Integral(photons_detected->FindBin(mean_det - stddev_det), photons_detected->FindBin(mean_det + stddev_det));
    int entries_2sigma_det = photons_detected->Integral(photons_detected->FindBin(mean_det - 2*stddev_det), photons_detected->FindBin(mean_det + 2*stddev_det));

    double perc_1sigma_det = 100.0 * entries_1sigma_det / totalEntries_det;
    double perc_2sigma_det = 100.0 * entries_2sigma_det / totalEntries_det;

    // Mostrar estadísticas
    TPaveText *pave_det = new TPaveText(0.6, 0.6, 0.89, 0.89, "NDC");
    pave_det->SetFillColor(0);
    pave_det->SetBorderSize(1);
    pave_det->SetTextFont(42);
    pave_det->AddText(Form("Mean = %.3f Fotones", mean_det));
    pave_det->AddText(Form("Sigma = %.3f Fotones", stddev_det));
    pave_det->AddText(Form("2*Sigma = %.3f Fotones", 2*stddev_det));
    pave_det->AddText(Form("%% in [Mean±1#sigma]: %.1f%%", perc_1sigma_det));
    pave_det->AddText(Form("%% in [Mean±2#sigma]: %.1f%%", perc_2sigma_det));
    pave_det->Draw();

canvas_11->SetGrid();
canvas_11->Update();
canvas_11->SaveAs("figures_gap_mu_second/fotones_detectados_20gap_muSec.png");


// (8) layer B  

TCanvas *canvas_13 = new TCanvas("canvas_13", "Histogram Total Detected Photons for Muons with absorber in B", 1600, 1200);
TH1D *photons_detected_B = new TH1D("detected_photons_B", "Total detected photons for muons with absorber in B", 97, 0,5200);

photons_detected_B->SetLineColor(kGreen);
photons_detected_B->SetFillColor(kGreen);
photons_detected_B->SetFillStyle(3001);



for (Long64_t i = 0; i < nEntries; ++i) {
    tree->GetEntry(i);
    if (total_det_pho_B != 0 ){
    photons_detected_B->Fill(total_det_pho_B);  
    }   
}
photons_detected_B->SetTitle("Fotones detectados por capa B por secundarias - Absorbedor 70 cm - Gap 20 cm - 3 Fibras Muones");
photons_detected_B->GetXaxis()->SetTitle("Fotones detectados");
photons_detected_B->GetYaxis()->SetTitle("Entradas");

photons_detected_B->Draw("HIST");

//información importante para fotones detectados generados por secundarias
Int_t bin_max_B = photons_detected_B->GetMaximumBin();
double moda_det_B = photons_detected_B->GetBinCenter(bin_max_B);
double entries_moda_bin_B = photons_detected_B->GetBinContent(bin_max_B);
cout << "\n   MODA  en B  " <<endl; 
cout << "Bin con máximo: " << bin_max_B << endl;
cout << "Número de entradas en ese bin (moda): " << entries_moda_bin_B <<"\n"<< endl;


// Cálculo del promedio y desviación estándar
    double mean_det_B = photons_detected_B->GetMean();
    double stddev_det_B = photons_detected_B->GetStdDev();

    // Líneas verticales
    double yMax_det_B = photons_detected_B->GetMaximum();
    TLine *line_mean_det_B = new TLine(mean_det_B, 0, mean_det_B, yMax_det_B);
    line_mean_det_B->SetLineColor(kBlue);
    line_mean_det_B->SetLineWidth(2);
    line_mean_det_B->SetLineStyle(2);
    line_mean_det_B->Draw("same");

        //moda
    TLine *line_moda_det_B = new TLine(moda_det_B, 0, moda_det_B, yMax_det_B);
    line_moda_det_B->SetLineColor(kRed);
    line_moda_det_B->SetLineWidth(2);
    line_moda_det_B->SetLineStyle(1);
    line_moda_det_B->Draw("same");

    // 1 sigma
    TLine *line_m1_det_B = new TLine(mean_det_B - stddev_det_B, 0, mean_det_B - stddev_det_B, yMax_det_B);
    TLine *line_p1_det_B = new TLine(mean_det_B + stddev_det_B, 0, mean_det_B + stddev_det_B, yMax_det_B);
    line_m1_det_B->SetLineColor(kGreen+2);
    line_p1_det_B->SetLineColor(kGreen+2);
    line_m1_det_B->SetLineWidth(2);
    line_p1_det_B->SetLineWidth(2);
    line_m1_det_B->SetLineStyle(2);
    line_p1_det_B->SetLineStyle(2);
    line_m1_det_B->Draw("same");
    line_p1_det_B->Draw("same");

    // 2 sigma
    TLine *line_m2_det_B = new TLine(mean_det_B - 2*stddev_det_B, 0, mean_det_B - 2*stddev_det_B, yMax_det_B);
    TLine *line_p2_det_B = new TLine(mean_det_B + 2*stddev_det_B, 0, mean_det_B + 2*stddev_det_B, yMax_det_B);
    line_m2_det_B->SetLineColor(kOrange+7);
    line_p2_det_B->SetLineColor(kOrange+7);
    line_m2_det_B->SetLineWidth(2);
    line_p2_det_B->SetLineWidth(2);
    line_m2_det_B->SetLineStyle(2);
    line_p2_det_B->SetLineStyle(2);
    line_m2_det_B->Draw("same");
    line_p2_det_B->Draw("same");

    // Entradas dentro de ±1σ y ±2σ
    int totalEntries_det_B = photons_detected_B->GetEntries();
    int entries_1sigma_det_B = photons_detected_B->Integral(photons_detected_B->FindBin(mean_det_B - stddev_det_B), photons_detected_B->FindBin(mean_det_B + stddev_det_B));
    int entries_2sigma_det_B = photons_detected_B->Integral(photons_detected_B->FindBin(mean_det_B - 2*stddev_det_B), photons_detected_B->FindBin(mean_det_B + 2*stddev_det_B));

    double perc_1sigma_det_B = 100.0 * entries_1sigma_det_B / totalEntries_det_B;
    double perc_2sigma_det_B = 100.0 * entries_2sigma_det_B / totalEntries_det_B;

    // Mostrar estadísticas
    TPaveText *pave_det_B = new TPaveText(0.6, 0.6, 0.89, 0.89, "NDC");
    pave_det_B->SetFillColor(0);
    pave_det_B->SetBorderSize(1);
    pave_det_B->SetTextFont(42);
    pave_det_B->AddText(Form("Mean = %.3f Fotones", mean_det_B));
    pave_det_B->AddText(Form("Sigma = %.3f Fotones", stddev_det_B));
    pave_det_B->AddText(Form("2*Sigma = %.3f Fotones", 2*stddev_det_B));
    pave_det_B->AddText(Form("%% in [Mean±1#sigma]: %.1f%%", perc_1sigma_det_B));
    pave_det_B->AddText(Form("%% in [Mean±2#sigma]: %.1f%%", perc_2sigma_det_B));
    pave_det_B->AddText(Form("Moda = %.1f Fotones", moda_det_B));
    pave_det_B->Draw();

canvas_13->SetGrid();
canvas_13->Update();
canvas_13->SaveAs("figures_gap_mu_second/fotones_detectados_B_20gap_muSec.png");


// (9) layer A  

TCanvas *canvas_12 = new TCanvas("canvas_12", "Histogram Total Detected Photons for Muons with absorber in A", 1600, 1200);
TH1D *photons_detected_A = new TH1D("detected_photons_A", "Total detected photons for muons with absorber in A", 97, 0,3200);

photons_detected_A->SetLineColor(kGreen);
photons_detected_A->SetFillColor(kGreen);
photons_detected_A->SetFillStyle(3001);



for (Long64_t i = 0; i < nEntries; ++i) {
    tree->GetEntry(i);
    if (total_det_pho_A != 0 ){
    photons_detected_A->Fill(total_det_pho_A);  
    }   
}
photons_detected_A->SetTitle("Fotones detectados por capa A por secundarias - Absorbedor 70 cm - GAp 20 cm - 3 Fibras Muones");
photons_detected_A->GetXaxis()->SetTitle("Fotones detectados");
photons_detected_A->GetYaxis()->SetTitle("Entradas");

photons_detected_A->Draw("HIST");

//información importante para fotones detectados generados por secundarias
Int_t bin_max = photons_detected_A->GetMaximumBin();
double moda_det_A = photons_detected_A->GetBinCenter(bin_max);
double entries_moda_bin = photons_detected_A->GetBinContent(bin_max);
double x_moda_A = photons_detected_A->GetXaxis()->GetBinCenter(bin_max);

cout << "\n   MODA  en A  " <<endl; 
cout << "Bin con máximo: " << bin_max << endl;
cout << "Valor de X correspondiente a la moda: " << x_moda_A << endl;
cout << "Número de entradas en ese bin (moda): " << entries_moda_bin <<"\n"<< endl;

// Cálculo del promedio y desviación estándar
    double mean_det_A = photons_detected_A->GetMean();
    double stddev_det_A = photons_detected_A->GetStdDev();

    // Líneas verticales
    double yMax_det_A = photons_detected_A->GetMaximum();
    TLine *line_mean_det_A = new TLine(mean_det_A, 0, mean_det_A, yMax_det_A);
    line_mean_det_A->SetLineColor(kBlue);
    line_mean_det_A->SetLineWidth(2);
    line_mean_det_A->SetLineStyle(2);
    line_mean_det_A->Draw("same");


    //moda
    TLine *line_moda_det_A = new TLine(moda_det_A, 0, moda_det_A, yMax_det_A);
line_moda_det_A->SetLineColor(kRed);
line_moda_det_A->SetLineWidth(2);
line_moda_det_A->SetLineStyle(1);
line_moda_det_A->Draw("same");


    // 1 sigma
    TLine *line_m1_det_A = new TLine(mean_det_A - stddev_det_A, 0, mean_det_A - stddev_det_A, yMax_det_A);
    TLine *line_p1_det_A = new TLine(mean_det_A + stddev_det_A, 0, mean_det_A + stddev_det_A, yMax_det_A);
    line_m1_det_A->SetLineColor(kGreen+2);
    line_p1_det_A->SetLineColor(kGreen+2);
    line_m1_det_A->SetLineWidth(2);
    line_p1_det_A->SetLineWidth(2);
    line_m1_det_A->SetLineStyle(2);
    line_p1_det_A->SetLineStyle(2);
    line_m1_det_A->Draw("same");
    line_p1_det_A->Draw("same");

    // 2 sigma
    TLine *line_m2_det_A = new TLine(mean_det_A - 2*stddev_det_A, 0, mean_det_A - 2*stddev_det_A, yMax_det_A);
    TLine *line_p2_det_A = new TLine(mean_det_A + 2*stddev_det_A, 0, mean_det_A + 2*stddev_det_A, yMax_det_A);
    line_m2_det_A->SetLineColor(kOrange+7);
    line_p2_det_A->SetLineColor(kOrange+7);
    line_m2_det_A->SetLineWidth(2);
    line_p2_det_A->SetLineWidth(2);
    line_m2_det_A->SetLineStyle(2);
    line_p2_det_A->SetLineStyle(2);
    line_m2_det_A->Draw("same");
    line_p2_det_A->Draw("same");

    // Entradas dentro de ±1σ y ±2σ
    int totalEntries_det_A = photons_detected_A->GetEntries();
    int entries_1sigma_det_A = photons_detected_A->Integral(photons_detected_A->FindBin(mean_det_A - stddev_det_A), photons_detected_A->FindBin(mean_det_A + stddev_det_A));
    int entries_2sigma_det_A = photons_detected_A->Integral(photons_detected_A->FindBin(mean_det_A - 2*stddev_det_A), photons_detected_A->FindBin(mean_det_A + 2*stddev_det_A));

    double perc_1sigma_det_A = 100.0 * entries_1sigma_det_A / totalEntries_det_A;
    double perc_2sigma_det_A = 100.0 * entries_2sigma_det_A / totalEntries_det_A;

    // Mostrar estadísticas
    TPaveText *pave_det_A = new TPaveText(0.6, 0.6, 0.89, 0.89, "NDC");
    pave_det_A->SetFillColor(0);
    pave_det_A->SetBorderSize(1);
    pave_det_A->SetTextFont(42);
    pave_det_A->AddText(Form("Mean = %.3f Fotones", mean_det_A));
    pave_det_A->AddText(Form("Sigma = %.3f Fotones", stddev_det_A));
    pave_det_A->AddText(Form("2*Sigma = %.3f Fotones", 2*stddev_det_A));
    pave_det_A->AddText(Form("%% in [Mean±1#sigma]: %.1f%%", perc_1sigma_det_A));
    pave_det_A->AddText(Form("%% in [Mean±2#sigma]: %.1f%%", perc_2sigma_det_A));
    pave_det_A->AddText(Form("Moda = %.1f Fotones", moda_det_A));
    pave_det_A->Draw();

canvas_12->SetGrid();
canvas_12->Update();




// () ================================ TOTAL GENERATED PHOTONS ================================
// (10) ambas capas

TCanvas *canvas_14 = new TCanvas("canvas_14", "Histogram Total Generated Photons by sec Absorber 70 cm muons", 1600, 1200);
TH1D *photons_generated = new TH1D("Total_generated_photons_sec", "Total generated photons muons", 92, 0,330000);

photons_generated->SetLineColor(kBlue);
photons_generated->SetFillColor(kBlue);
photons_generated->SetFillStyle(3001);


for (Long64_t i = 0; i < nEntries; ++i) {
    tree->GetEntry(i);
    if (total_gen_pho > 0 ){
    photons_generated->Fill(total_gen_pho);  
    }   
}

photons_generated->SetTitle("Fotones generados por ambas capas por secundarias - Absorbedor 70 cm - Gap 20 cm - 3 Fibras Muones");
photons_generated->GetXaxis()->SetTitle("Fotones");
photons_generated->GetYaxis()->SetTitle("Entradas");

photons_generated->Draw("HIST");

//información importante para fotones  generados por secundarias
Int_t bin_max_gen_sec = photons_generated->GetMaximumBin();
double moda_gen = photons_generated->GetBinCenter(bin_max_gen_sec);
double entries_moda_bin_gen = photons_generated->GetBinContent(bin_max_gen_sec);
double x_moda_gen = photons_generated->GetXaxis()->GetBinCenter(bin_max_gen_sec);
cout << "\n   MODA  en Fotones Generados Ambas capas  " <<endl; 
cout << "Bin con máximo: " << bin_max_gen_sec << endl;
cout << "Valor de X correspondiente a la moda: " << x_moda_gen << endl;
cout << "Número de entradas en ese bin (moda): " << entries_moda_bin_gen <<"\n"<< endl;

// Cálculo del promedio y desviación estándar
    double mean_gen = photons_generated->GetMean();
    double stddev_gen = photons_generated->GetStdDev();

    // Líneas verticales
    double yMax_gen = photons_generated->GetMaximum();
    TLine *line_mean_gen = new TLine(mean_gen, 0, mean_gen, yMax_gen);
    line_mean_gen->SetLineColor(kBlue);
    line_mean_gen->SetLineWidth(3);
    line_mean_gen->SetLineStyle(3);
    line_mean_gen->Draw("same");

        //moda
    TLine *line_moda_gen = new TLine(moda_gen, 0, moda_gen, yMax_gen);
    line_moda_gen->SetLineColor(kRed);
    line_moda_gen->SetLineWidth(2);
    line_moda_gen->SetLineStyle(1);
    line_moda_gen->Draw("same");

    // 1 sigma
    TLine *line_m1_gen = new TLine(mean_gen - stddev_gen, 0, mean_gen - stddev_gen, yMax_gen);
    TLine *line_p1_gen = new TLine(mean_gen + stddev_gen, 0, mean_gen + stddev_gen, yMax_gen);
    line_m1_gen->SetLineColor(kGreen+2);
    line_p1_gen->SetLineColor(kGreen+2);
    line_m1_gen->SetLineWidth(3);
    line_p1_gen->SetLineWidth(3);
    line_m1_gen->SetLineStyle(3);
    line_p1_gen->SetLineStyle(3);
    line_m1_gen->Draw("same");
    line_p1_gen->Draw("same");

    // 2 sigma
    TLine *line_m2_gen = new TLine(mean_gen - 2*stddev_gen, 0, mean_gen - 2*stddev_gen, yMax_gen);
    TLine *line_p2_gen = new TLine(mean_gen + 2*stddev_gen, 0, mean_gen + 2*stddev_gen, yMax_gen);
    line_m2_gen->SetLineColor(kOrange+7);
    line_p2_gen->SetLineColor(kOrange+7);
    line_m2_gen->SetLineWidth(3);
    line_p2_gen->SetLineWidth(3);
    line_m2_gen->SetLineStyle(3);
    line_p2_gen->SetLineStyle(3);
    line_m2_gen->Draw("same");
    line_p2_gen->Draw("same");

    // Entradas dentro de ±1σ y ±2σ
    int totalEntries_gen = photons_generated->GetEntries();
    int entries_1sigma_gen = photons_generated->Integral(photons_generated->FindBin(mean_gen - stddev_gen), photons_generated->FindBin(mean_gen + stddev_gen));
    int entries_2sigma_gen = photons_generated->Integral(photons_generated->FindBin(mean_gen - 2*stddev_gen), photons_generated->FindBin(mean_gen + 2*stddev_gen));

    double perc_1sigma_gen = 100.0 * entries_1sigma_gen / totalEntries_gen;
    double perc_2sigma_gen = 100.0 * entries_2sigma_gen / totalEntries_gen;

    // Mostrar estadísticas
    TPaveText *pave_gen = new TPaveText(0.6, 0.6, 0.89, 0.89, "NDC");
    pave_gen->SetFillColor(0);
    pave_gen->SetBorderSize(1);
    pave_gen->SetTextFont(42);
    pave_gen->AddText(Form("Mean = %.3f Fotones", mean_gen));
    pave_gen->AddText(Form("Sigma = %.3f Fotones", stddev_gen));
    pave_gen->AddText(Form("2*Sigma = %.3f Fotones", 2*stddev_gen));
    pave_gen->AddText(Form("%% in [Mean±1#sigma]: %.1f%%", perc_1sigma_gen));
    pave_gen->AddText(Form("%% in [Mean±2#sigma]: %.1f%%", perc_2sigma_gen));
    pave_gen->AddText(Form("Moda = %.1f Fotones", moda_gen));
    pave_gen->Draw();


canvas_14->SetGrid();
canvas_14->Update();


// (11) capa A

TCanvas *canvas_15 = new TCanvas("canvas_15", "Histogram Total Generated Photons by sec in A Absorber 70 cm muons", 1600, 1200);
TH1D *photons_generated_A = new TH1D("Total_generated_photons_sec_A", "Total generated photons  in A muons", 91, 0,100000);

photons_generated_A->SetLineColor(kBlue);
photons_generated_A->SetFillColor(kBlue);
photons_generated_A->SetFillStyle(3001);


for (Long64_t i = 0; i < nEntries; ++i) {
    tree->GetEntry(i);
    if (total_gen_pho_A > 0 ){
    photons_generated_A->Fill(total_gen_pho_A);  
    }   
}

photons_generated_A->SetTitle("Fotones generados en capa A por secundarias - Absorbedor 70 cm - GAp 20 cm - 3 Fibras Muones");
photons_generated_A->GetXaxis()->SetTitle("Fotones");
photons_generated_A->GetYaxis()->SetTitle("Entradas");

photons_generated_A->Draw("HIST");

//información importante para fotones  generados por secundarias
Int_t bin_max_gen_sec_A = photons_generated_A->GetMaximumBin();
double moda_gen_A = photons_generated_A->GetBinCenter(bin_max_gen_sec_A);
double entries_moda_bin_gen_A = photons_generated_A->GetBinContent(bin_max_gen_sec_A);
double x_moda_gen_A = photons_generated_A->GetXaxis()->GetBinCenter(bin_max_gen_sec_A);
cout << "\n   MODA  en Fotones Generados Capa A  " <<endl; 
cout << "Bin con máximo: " << bin_max_gen_sec_A << endl;
cout << "Valor de X correspondiente a la moda: " << x_moda_gen_A << endl;
cout << "Número de entradas en ese bin (moda): " << entries_moda_bin_gen_A <<"\n"<< endl;

// Cálculo del promedio y desviación estándar
    double mean_gen_A = photons_generated_A->GetMean();
    double stddev_gen_A = photons_generated_A->GetStdDev();

    // Líneas verticales
    double yMax_gen_A = photons_generated_A->GetMaximum();
    TLine *line_mean_gen_A = new TLine(mean_gen_A, 0, mean_gen_A, yMax_gen_A);
    line_mean_gen_A->SetLineColor(kBlue);
    line_mean_gen_A->SetLineWidth(3);
    line_mean_gen_A->SetLineStyle(3);
    line_mean_gen_A->Draw("same");

        //moda
    TLine *line_moda_gen_A = new TLine(moda_gen_A, 0, moda_gen_A, yMax_gen_A);
    line_moda_gen_A->SetLineColor(kRed);
    line_moda_gen_A->SetLineWidth(2);
    line_moda_gen_A->SetLineStyle(1);
    line_moda_gen_A->Draw("same");

    // 1 sigma
    TLine *line_m1_gen_A = new TLine(mean_gen_A - stddev_gen_A, 0, mean_gen_A - stddev_gen_A, yMax_gen_A);
    TLine *line_p1_gen_A = new TLine(mean_gen_A + stddev_gen_A, 0, mean_gen_A + stddev_gen_A, yMax_gen_A);
    line_m1_gen_A->SetLineColor(kGreen+2);
    line_p1_gen_A->SetLineColor(kGreen+2);
    line_m1_gen_A->SetLineWidth(3);
    line_p1_gen_A->SetLineWidth(3);
    line_m1_gen_A->SetLineStyle(3);
    line_p1_gen_A->SetLineStyle(3);
    line_m1_gen_A->Draw("same");
    line_p1_gen_A->Draw("same");

    // 2 sigma
    TLine *line_m2_gen_A = new TLine(mean_gen_A - 2*stddev_gen_A, 0, mean_gen_A - 2*stddev_gen_A, yMax_gen_A);
    TLine *line_p2_gen_A = new TLine(mean_gen_A + 2*stddev_gen_A, 0, mean_gen_A + 2*stddev_gen_A, yMax_gen_A);
    line_m2_gen_A->SetLineColor(kOrange+7);
    line_p2_gen_A->SetLineColor(kOrange+7);
    line_m2_gen_A->SetLineWidth(3);
    line_p2_gen_A->SetLineWidth(3);
    line_m2_gen_A->SetLineStyle(3);
    line_p2_gen_A->SetLineStyle(3);
    line_m2_gen_A->Draw("same");
    line_p2_gen_A->Draw("same");

    // Entradas dentro de ±1σ y ±2σ
    int totalEntries_gen_A = photons_generated_A->GetEntries();
    int entries_1sigma_gen_A = photons_generated_A->Integral(photons_generated_A->FindBin(mean_gen_A - stddev_gen_A), photons_generated_A->FindBin(mean_gen_A + stddev_gen_A));
    int entries_2sigma_gen_A = photons_generated_A->Integral(photons_generated_A->FindBin(mean_gen_A - 2*stddev_gen_A), photons_generated_A->FindBin(mean_gen_A + 2*stddev_gen_A));

    double perc_1sigma_gen_A = 100.0 * entries_1sigma_gen_A / totalEntries_gen_A;
    double perc_2sigma_gen_A = 100.0 * entries_2sigma_gen_A / totalEntries_gen_A;

    // Mostrar estadísticas
    TPaveText *pave_gen_A = new TPaveText(0.6, 0.6, 0.89, 0.89, "NDC");
    pave_gen_A->SetFillColor(0);
    pave_gen_A->SetBorderSize(1);
    pave_gen_A->SetTextFont(42);
    pave_gen_A->AddText(Form("Mean = %.3f Fotones", mean_gen_A));
    pave_gen_A->AddText(Form("Sigma = %.3f Fotones", stddev_gen_A));
    pave_gen_A->AddText(Form("2*Sigma = %.3f Fotones", 2*stddev_gen_A));
    pave_gen_A->AddText(Form("%% in [Mean±1#sigma]: %.1f%%", perc_1sigma_gen_A));
    pave_gen_A->AddText(Form("%% in [Mean±2#sigma]: %.1f%%", perc_2sigma_gen_A));
    pave_gen_A->AddText(Form("Moda = %.1f Fotones", moda_gen_A));
    pave_gen_A->Draw();


canvas_15->SetGrid();
canvas_15->Update();


// (12) capa B

TCanvas *canvas_16 = new TCanvas("canvas_16", "Histogram Total Generated Photons by sec in B Absorber 70 cm muons", 1600, 1200);
TH1D *photons_generated_B = new TH1D("Total_generated_photons_sec_B", "Total generated photons  in B muons", 91, 0,125000);

photons_generated_B->SetLineColor(kBlue);
photons_generated_B->SetFillColor(kBlue);
photons_generated_B->SetFillStyle(3001);


for (Long64_t i = 0; i < nEntries; ++i) {
    tree->GetEntry(i);
    if (total_gen_pho_B > 0 ){
    photons_generated_B->Fill(total_gen_pho_B);  
    }   
}

photons_generated_B->SetTitle("Fotones generados en capa B por secundarias - Absorbedor 70 cm - GAp 20 cm - 3 Fibras Muones");
photons_generated_B->GetXaxis()->SetTitle("Fotones");
photons_generated_B->GetYaxis()->SetTitle("Entradas");

photons_generated_B->Draw("HIST");

//información importante para fotones  generados por secundarias
Int_t bin_max_gen_sec_B = photons_generated_B->GetMaximumBin();
double moda_gen_B = photons_generated_B->GetBinCenter(bin_max_gen_sec_B);
double entries_moda_bin_gen_B = photons_generated_B->GetBinContent(bin_max_gen_sec_B);
double x_moda_gen_B = photons_generated_B->GetXaxis()->GetBinCenter(bin_max_gen_sec_B);
cout << "\n   MODA  en Fotones Generados Capa B  " <<endl; 
cout << "Bin con máximo: " << bin_max_gen_sec_B << endl;
cout << "Valor de X correspondiente a la moda: " << x_moda_gen_B << endl;
cout << "Número de entradas en ese bin (moda): " << entries_moda_bin_gen_B <<"\n"<< endl;

// Cálculo del promedio y desviación estándar
    double mean_gen_B = photons_generated_B->GetMean();
    double stddev_gen_B = photons_generated_B->GetStdDev();

    // Líneas verticales
    double yMax_gen_B = photons_generated_B->GetMaximum();
    TLine *line_mean_gen_B = new TLine(mean_gen_B, 0, mean_gen_B, yMax_gen_B);
    line_mean_gen_B->SetLineColor(kBlue);
    line_mean_gen_B->SetLineWidth(3);
    line_mean_gen_B->SetLineStyle(3);
    line_mean_gen_B->Draw("same");

        //moda
    TLine *line_moda_gen_B = new TLine(moda_gen_B, 0, moda_gen_B, yMax_gen_B);
    line_moda_gen_B->SetLineColor(kRed);
    line_moda_gen_B->SetLineWidth(2);
    line_moda_gen_B->SetLineStyle(1);
    line_moda_gen_B->Draw("same");

    // 1 sigma
    TLine *line_m1_gen_B = new TLine(mean_gen_B - stddev_gen_B, 0, mean_gen_B - stddev_gen_B, yMax_gen_B);
    TLine *line_p1_gen_B = new TLine(mean_gen_B + stddev_gen_B, 0, mean_gen_B + stddev_gen_B, yMax_gen_B);
    line_m1_gen_B->SetLineColor(kGreen+2);
    line_p1_gen_B->SetLineColor(kGreen+2);
    line_m1_gen_B->SetLineWidth(3);
    line_p1_gen_B->SetLineWidth(3);
    line_m1_gen_B->SetLineStyle(3);
    line_p1_gen_B->SetLineStyle(3);
    line_m1_gen_B->Draw("same");
    line_p1_gen_B->Draw("same");

    // 2 sigma
    TLine *line_m2_gen_B = new TLine(mean_gen_B - 2*stddev_gen_B, 0, mean_gen_B - 2*stddev_gen_B, yMax_gen_B);
    TLine *line_p2_gen_B = new TLine(mean_gen_B + 2*stddev_gen_B, 0, mean_gen_B + 2*stddev_gen_B, yMax_gen_B);
    line_m2_gen_B->SetLineColor(kOrange+7);
    line_p2_gen_B->SetLineColor(kOrange+7);
    line_m2_gen_B->SetLineWidth(3);
    line_p2_gen_B->SetLineWidth(3);
    line_m2_gen_B->SetLineStyle(3);
    line_p2_gen_B->SetLineStyle(3);
    line_m2_gen_B->Draw("same");
    line_p2_gen_B->Draw("same");

    // Entradas dentro de ±1σ y ±2σ
    int totalEntries_gen_B = photons_generated_B->GetEntries();
    int entries_1sigma_gen_B = photons_generated_B->Integral(photons_generated_B->FindBin(mean_gen_B - stddev_gen_B), photons_generated_B->FindBin(mean_gen_B + stddev_gen_B));
    int entries_2sigma_gen_B = photons_generated_B->Integral(photons_generated_B->FindBin(mean_gen_B - 2*stddev_gen_B), photons_generated_B->FindBin(mean_gen_B + 2*stddev_gen_B));

    double perc_1sigma_gen_B = 100.0 * entries_1sigma_gen_B / totalEntries_gen_B;
    double perc_2sigma_gen_B = 100.0 * entries_2sigma_gen_B / totalEntries_gen_B;

    // Mostrar estadísticas
    TPaveText *pave_gen_B = new TPaveText(0.6, 0.6, 0.89, 0.89, "NDC");
    pave_gen_B->SetFillColor(0);
    pave_gen_B->SetBorderSize(1);
    pave_gen_B->SetTextFont(42);
    pave_gen_B->AddText(Form("Mean = %.3f Fotones", mean_gen_B));
    pave_gen_B->AddText(Form("Sigma = %.3f Fotones", stddev_gen_B));
    pave_gen_B->AddText(Form("2*Sigma = %.3f Fotones", 2*stddev_gen_B));
    pave_gen_B->AddText(Form("%% in [Mean±1#sigma]: %.1f%%", perc_1sigma_gen_B));
    pave_gen_B->AddText(Form("%% in [Mean±2#sigma]: %.1f%%", perc_2sigma_gen_B));
    pave_gen_B->AddText(Form("Moda = %.1f Fotones", moda_gen_B));
    pave_gen_B->Draw();


canvas_16->SetGrid();
canvas_16->Update();




// (7)                                             TOTAL detected photons vs momentun (TH2D) 


/*TCanvas* canvas_18 = new TCanvas("canva_18", "Total detected photons  vs Momentum [GeV/c] with Absorber for Muons", 1600, 1200);
TH2D *graph_18 = new TH2D("graph_18", "Total detected photons  vs Momentum [GeV/c] with Absorber for Muons",400, 0.1, 2.5, 400, 0, 5400);
tree->Draw("Total_Photons_Detected:P_t>>graph_18", "Total_Photons_Detected > 0","COLZ");

graph_18->SetTitle("Momento transverso [GeV/c] vs Fotones detectados - Absorbedor 70 cm - Gap 20 cm - 2 Fibras Muones");
graph_18->GetXaxis()->SetTitle("Momento Transverso [GeV/c]");
graph_18->GetYaxis()->SetTitle("Fotones detectados");

canvas_18->SetGrid();
graph_18->Draw("COLZ");
canvas_18->Update();
canvas_18->Update();
canvas_18->Draw();



// (8)                                             TOTAL generated photons vs momentun (TH2D) 


TCanvas* canvas_20 = new TCanvas("canvas_20", "Total generated photons vs Momentum [GeV/c] with Absorber for Muons", 1600, 1200);
TH2D *graph_20 = new TH2D("graph_20", "Total generated photons vs Momentum [GeV/c] with Absorber for Muons",400, 0.1, 2.5, 400, 0, 220000);
tree->Draw("Total_Photons_Generated:P_t>>graph_20", "Total_Photons_Generated > 0","COLZ");

graph_20->SetTitle("Momento transverso [GeV/c] vs Fotones generados - Absorbedor 70 cm - Gap 20 cm - 2 Fibras Muones");
graph_20->GetXaxis()->SetTitle("Momento transverso [GeV/c]");
graph_20->GetYaxis()->SetTitle("Fotones generados");

canvas_20->SetGrid();
graph_20->Draw("COLZ");
canvas_20->Update();
canvas_20->Update();
canvas_20->Draw();*/



//                       Detected photons vs momentun (TH2D) 

// (13) Capa A
TCanvas* canvas_17 = new TCanvas("canvas_17", "Total detected photons vs Momentum [GeV/c] with Absorber for Muons in Layer A by secondaries", 1600, 1200);
TH2D *graph_17 = new TH2D("graph_17", "Total detected photons vs Momentum [GeV/c] with Absorber for Muons in layer A by secondaries",500, 0.1, 2.5, 500, 0, 3200);
tree->Draw("Total_Detected_Photons_A_sec:P_t>>graph_17", "Total_Detected_Photons_A_sec > 0","COLZ");

graph_17->SetTitle("Momento transverso [GeV/c] vs Fotones detectados en capa A por secundarias- Absorbedor 70 cm - Gap 20 cm - 3 Fibras Muones");
graph_17->GetXaxis()->SetTitle("Momento transverso [GeV/c]");
graph_17->GetYaxis()->SetTitle("Fotones detectados en capa A");
graph_17->SetStats(0);

TPaveText *pave_detA = new TPaveText(0.60, 0.80, 0.88, 0.88, "NDC"); 
pave_detA->SetFillColor(0);
pave_detA->SetBorderSize(1);
pave_detA->SetTextFont(42);
pave_detA->SetTextSize(0.03);
pave_detA->AddText(Form("Media en Y = %.3f MeV", mean_det_A));
pave_detA->AddText(Form("Sigma = %.3f MeV", stddev_det_A));

canvas_17->SetGrid();
graph_17->Draw("COLZ");
pave_detA->Draw();
canvas_17->Update();
canvas_17->Draw();


// (14) Capa B
TCanvas* canvas_18 = new TCanvas("canvas_18", "Total detected photons vs Momentum [GeV/c] with Absorber for Muons in Layer B by secondaries", 1600, 1200);
TH2D *graph_18 = new TH2D("graph_18", "Total detected photons vs Momentum [GeV/c] with Absorber for Muons in layer B by secondaries",500, 0.1, 2.5, 500, 0, 5300);
tree->Draw("Total_Detected_Photons_B_sec:P_t>>graph_18", "Total_Detected_Photons_B_sec > 0","COLZ");

graph_18->SetTitle("Momento transverso [GeV/c] vs Fotones detectados en capa B por secundarias- Absorbedor 70 cm - Gap 20 cm - 3 Fibras Muones");
graph_18->GetXaxis()->SetTitle("Momento transverso [GeV/c]");
graph_18->GetYaxis()->SetTitle("Fotones detectados en capa B");
graph_18->SetStats(0);

TPaveText *pave_detB = new TPaveText(0.60, 0.80, 0.88, 0.88, "NDC"); 
pave_detB->SetFillColor(0);
pave_detB->SetBorderSize(1);
pave_detB->SetTextFont(42);
pave_detB->SetTextSize(0.03);
pave_detB->AddText(Form("Media en Y = %.3f MeV", mean_det_B));
pave_detB->AddText(Form("Sigma = %.3f MeV", stddev_det_B));

canvas_18->SetGrid();
graph_18->Draw("COLZ");
pave_detB->Draw();
canvas_18->Update();
canvas_18->Draw();


// () Capa A                                          TOTAL generated photons vs momentun (TH2D) 


TCanvas* canvas_20 = new TCanvas("canvas_20", "Total generated photons vs Momentum [GeV/c] with Absorber in A by secondaries ", 1600, 1200);
TH2D *graph_20 = new TH2D("graph_20", "Total generated photons vs Momentum [GeV/c] with Absorber   in A by secondaries",400, 0.1, 2.5, 400, 0, 60000);
tree->Draw("Total_Photons_Generated:P_t>>graph_20", "Total_Photons_Generated > 0","COLZ");

graph_20->SetTitle("Momento transverso [GeV/c] vs Fotones generados en capa A por secundarias - Absorbedor 70 cm - Gap 20 cm - 3 Fibras piones");
graph_20->GetXaxis()->SetTitle("Momento transverso [GeV/c]");
graph_20->GetYaxis()->SetTitle("Fotones generados");
graph_20->SetStats(0);

TPaveText *pave_genA = new TPaveText(0.60, 0.80, 0.88, 0.88, "NDC"); 
pave_genA->SetFillColor(0);
pave_genA->SetBorderSize(1);
pave_genA->SetTextFont(42);
pave_genA->SetTextSize(0.03);
pave_genA->AddText(Form("Media en Y = %.3f MeV", mean_gen_A));
pave_genA->AddText(Form("Sigma = %.3f MeV", stddev_gen_A));


canvas_20->SetGrid();
graph_20->Draw("COLZ");
pave_genA->Draw();
canvas_20->Update();
canvas_20->Draw();
//canvas_20->SaveAs("figures_gap_mu_prime/.png");


// () Capa B

TCanvas* canvas_28 = new TCanvas("canvas_28", "Total generated photons vs Momentum [GeV/c] with Absorber by secondaries in B", 1600, 1200);
TH2D *graph_28 = new TH2D("graph_28", "Total generated photons vs Momentum [GeV/c] with Absorber  by secondaries in  B",600, 0.1, 2.5, 600, 0, 70000);
tree->Draw("Total_Generated_Photons_B:P_t>>graph_28", "Total_Generated_Photons_B > 0","COLZ");

graph_28->SetTitle("Momento transverso [GeV/c] vs Fotones generados en capa B por secundarias - Absorbedor 70 cm - Gap 20 cm - 3 Fibras piones");
graph_28->GetXaxis()->SetTitle("Momento transverso [GeV/c]");
graph_28->GetYaxis()->SetTitle("Fotones generados");
graph_28->SetStats(0);

TPaveText *pave_genB = new TPaveText(0.60, 0.80, 0.88, 0.88, "NDC"); 
pave_genB->SetFillColor(0);
pave_genB->SetBorderSize(1);
pave_genB->SetTextFont(42);
pave_genB->SetTextSize(0.03);
pave_genB->AddText(Form("Media en Y = %.3f MeV", mean_gen_B));
pave_genB->AddText(Form("Sigma = %.3f MeV", stddev_gen_B));

canvas_28->SetGrid();
graph_28->Draw("COLZ");
pave_genB->Draw();
canvas_28->Update();
canvas_28->Draw();
//canvas_28->SaveAs("figures_gap_mu_prime/.png");




//================================================  AVERAGE DETECTED & GENERATED PHOTONS  ========================================================

//vector<Double_t> total_detected(20, 0); 
vector<Double_t> total_detected_A(20, 0);
vector<Double_t> total_detected_B(20, 0);

//vector<Double_t> total_generated(20, 0); 
vector<Double_t> total_generated_A(20, 0);
vector<Double_t> total_generated_B(20, 0);

vector<int> HitCounts_II(20, 0);

std::vector<double> momentumEdges_II = {0.10, 0.22, 0.34, 0.46, 0.58, 0.7, 0.82, 0.94, 1.06, 1.18, 1.30, 1.42, 1.54, 1.66, 1.78, 1.9, 2.02, 2.14, 2.26, 2.38, 2.50};


for (Long64_t i = 0; i < nEntries; ++i) {

   tree->GetEntry(i);
   int momentumRange = -1;

   for (int j = 0; j < 20; ++j) {
       if (p_t >= momentumEdges_II[j] && p_t < momentumEdges_II[j+1]) {
           momentumRange = j;
           break;
           }
       }

       if(Hit == 1){
        HitCounts_II[momentumRange]++;
       //total_detected[momentumRange]+= total_detected_gammas;
       //total_generated[momentumRange]+= total_generated_gammas;
       }  

       total_detected_A[momentumRange] += total_det_pho_A;
       total_generated_A[momentumRange] += total_gen_pho_A;

       total_detected_B[momentumRange] += total_det_pho_B;
       total_generated_B[momentumRange] += total_gen_pho_B;
   }



//vector<Double_t> yValues_avg_detected;
//vector<Double_t> yValues_avg_generated;
//===========================================
vector<Double_t> xValues_II;           //===
//===========================================



cout << "\n"<< endl; 
//------------------------------------------------------------------------------------------------------------------
vector<Double_t> yValues_avg_detected_A;
vector<Double_t> yValues_avg_generated_A;
cout << "=========|  [A] PROMEDIOS FOTONES DETECTADOS (Y GENERADOS)  |=========" << endl;
cout << "\n"<< endl;

for (int i = 0; i < 20; ++i) {

       double avgDetec_A = (HitCounts_II[i] > 0) ? total_detected_A[i] / HitCounts_II[i] : 0.0;
       yValues_avg_detected_A.push_back(avgDetec_A);
        
        cout << "Rango " << i + 1 << " (" << (i * 0.12) + 0.1 << " GeV - " << ((i + 1) * 0.12) + 0.1
            << " GeV):     " << HitCounts_II[i] << " hits,        " << total_detected_A[i] << "  suma de fotones detectados en A. " 
            << "       Promedio:     " << avgDetec_A << " fotones detectados en A. " << endl; 
   }
cout << "\n"<< endl; 


for (int i = 0; i < 20; ++i) {

       double avgGener_A = (HitCounts_II[i] > 0) ? total_generated_A[i] / HitCounts_II[i] : 0.0;
       yValues_avg_generated_A.push_back(avgGener_A);
        
        cout << "Rango " << i + 1 << " (" << (i * 0.12) + 0.1 << " GeV - " << ((i + 1) * 0.12) + 0.1
            << " GeV):     " << HitCounts_II[i] << " hits,        " << total_generated_A[i] << "  suma de fotones generados en A. " 
            << "       Promedio:     " << avgGener_A << " fotones generados en A" << endl; 
   }
cout << "\n"<< endl;




//------------------------------------------------------------------------------------------------------------------
vector<Double_t> yValues_avg_detected_B;
vector<Double_t> yValues_avg_generated_B;
cout << "=========|  [B] PROMEDIOS FOTONES DETECTADOS Y GENERADOS TOTALES  |=========" << endl;
cout << "\n"<< endl;

for (int i = 0; i < 20; ++i) {

       double avgDetec_B = (HitCounts_II[i] > 0) ? total_detected_B[i] / HitCounts_II[i] : 0.0;
       yValues_avg_detected_B.push_back(avgDetec_B);
        
        cout << "Rango " << i + 1 << " (" << (i * 0.12) + 0.1 << " GeV - " << ((i + 1) * 0.12) + 0.1
            << " GeV):     " << HitCounts_II[i] << " hits,        " << total_detected_B[i] << "  suma de fotones detectados en B. " 
            << "       Promedio:     " << avgDetec_B << " fotones detectados en B. " << endl; 
   }
cout << "\n"<< endl; 


for (int i = 0; i < 20; ++i) {

       double avgGener_B = (HitCounts_II[i] > 0) ? total_generated_B[i] / HitCounts_II[i] : 0.0;
       yValues_avg_generated_B.push_back(avgGener_B);
        
        cout << "Rango " << i + 1 << " (" << (i * 0.12) + 0.1 << " GeV - " << ((i + 1) * 0.12) + 0.1
            << " GeV):     " << HitCounts_II[i] << " hits,        " << total_generated_B[i] << "  suma de fotones generados en B. " 
            << "       Promedio:     " << avgGener_B << " fotones generados en B" << endl; 
   }
cout << "\n"<< endl;




// ...................................|  AVERAGE DETECTED / GENERATED PHOTONS PLOTS |...................................

// (15) Average total detected

//Average detected | A |

/*TCanvas* canvas_31 = new TCanvas("canvas_31", "Average detected photons vs Transverse Momentum for muons with absorber in Layer A", 1600, 1200);
TGraph* graph_31 = new TGraph(xValues_II.size(), &xValues_II[0], &yValues_avg_detected_A[0]);
//TGraph* NoAbs = new TGraph(xValues2.size(), &xValues2[0], &yValues2[0]);
graph_31->SetTitle("Momento transverso [GeV/c] vs Promedio de fotones detectados en capa A por secundarias - Absorbedor 70 cm - Gap 20 cm - 3 Fibras Muones");
graph_31->SetMarkerStyle(34);
graph_31->SetMarkerColor(kRed-4); 
graph_31->SetMarkerSize(1.5);
graph_31->GetXaxis()->SetTitle("Momento transverso [GeV/c]");

graph_31->GetYaxis()->SetTitle("Promedio fotones detectados en capa A por secundarias");

graph_31->Draw("AP");


TLegend* legend_31 = new TLegend(0.7, 0.7, 0.9, 0.9);
legend_31->AddEntry(graph_31, "Gap: 20 cm", "lp");
legend_31->Draw();

canvas_31->SetGrid();
canvas_31->Update();


// (16) Average generated | A |

TCanvas* canvas_32 = new TCanvas("canvas_32", "Average generated photons vs Transverse Momentum for muons with absorber in Layer A", 1600, 1200);
TGraph* graph_32 = new TGraph(xValues_II.size(), &xValues_II[0], &yValues_avg_generated_A[0]);
//TGraph* NoAbs = new TGraph(xValues2.size(), &xValues2[0], &yValues2[0]);
graph_32->SetTitle("Momento transverso [GeV/c] vs Promedio de fotones generados en capa A por secundarias - Absorbedor 70 cm - Gap 20 cm - 3 Fibras Muones");
graph_32->SetMarkerStyle(43);
graph_32->SetMarkerColor(kOrange+8); 
graph_32->SetMarkerSize(1.5);
graph_32->GetXaxis()->SetTitle("Momento transverso [GeV/c]");

graph_32->GetYaxis()->SetTitle("Promedio fotones generados en A por secundarias ");

graph_32->Draw("AP");

TLegend* legend_32 = new TLegend(0.7, 0.7, 0.9, 0.9);
legend_32->AddEntry(graph_32, "Gap: 20 cm", "lp");

legend_32->Draw();

canvas_32->SetGrid();
canvas_32->Update();



// (17) Average detected | B |

TCanvas* canvas_33 = new TCanvas("canvas_33", "Average detected photons vs Transverse Momentum for muons with absorber in Layer B", 1600, 1200);
TGraph* graph_33 = new TGraph(xValues_II.size(), &xValues_II[0], &yValues_avg_detected_B[0]);
//TGraph* NoAbs = new TGraph(xValues2.size(), &xValues2[0], &yValues2[0]);
graph_33->SetTitle("Momento transverso [GeV/c] vs Promedio de fotones detectados en capa B por secundarias - Absorbedor 70 cm - Gap 20 cm - 3 Fibras Muones");
graph_33->SetMarkerStyle(33);
graph_33->SetMarkerColor(kMagenta+2); 
graph_33->SetMarkerSize(1.5);
graph_33->GetXaxis()->SetTitle("Momento transverso [GeV/c]");

graph_33->GetYaxis()->SetTitle("Promedio de fotones detectados en  B por secundarias");

graph_33->Draw("AP");


TLegend* legend_33 = new TLegend(0.7, 0.7, 0.9, 0.9);
legend_33->AddEntry(graph_33, "Gap: 20 cm", "lp");

legend_33->Draw();

canvas_33->SetGrid();
canvas_33->Update();


// (18) Average generated | B |

TCanvas* canvas_34 = new TCanvas("canvas_34", "Average generated photons vs Transverse Momentum for muons with absorber in Layer B", 1600, 1200);
TGraph* graph_34 = new TGraph(xValues_II.size(), &xValues_II[0], &yValues_avg_generated_B[0]);

graph_34->SetTitle("Momento transverso [GeV/c] vs Promedio de fotones generados en capa B por secundarias - Absorbedor 70 cm - Gap 20 cm - 3 Fibras Muones");
graph_34->SetMarkerStyle(47);
graph_34->SetMarkerColor(kViolet+8); 
graph_34->SetMarkerSize(1.5);
graph_34->GetXaxis()->SetTitle("Momento transverso [GeV/c]");

graph_34->GetYaxis()->SetTitle("Promedio fotones generados en  B por secundarias");

graph_34->Draw("AP");



TLegend* legend_34 = new TLegend(0.7, 0.7, 0.9, 0.9);
legend_34->AddEntry(graph_34, "Gap: 20 cm", "lp");

legend_34->Draw();

canvas_34->SetGrid();
canvas_34->Update();*/





//  ======================================  DISPERSSION ANGLE RESPECT TO AXIS Y  ======================================




// (19) ================================================================|  HITS POSSITIONS AND ACEPTANCE  |==============================================


TCanvas *XZ = new TCanvas("position_x_z","Position XZ for muons in the Module", 1700, 1300);
    //XZ->SetGrid();

    TH2D *xza1 = new TH2D("xza1","Posiciones XZ de impacto en ambas capas por secundarias por Muones - Abosrbedor 70 cm - Gap 20 cm - 3 Fibras Muones",500,-60,60,500,-60,60 );
    TH2D *xzb1 = new TH2D("xzb1","Posiciones XZ de impacto en ambas capas por secundarias por Muones - Abosrbedor 70 cm - Gap 20 cm - 3 Fibras Muones ",500,-60,60,500,-60,60 );

                                                                                    
    tree2->Draw("Position_z_Detected_On_Layer_A_s:Position_x_Detected_On_Layer_A_s>> xza1", "!(Position_x_Detected_On_Layer_A_s==0 && Position_z_Detected_On_Layer_A_s==0)", "COLZ");
    tree2->Draw("Position_z_Detected_On_Layer_B_s:Position_x_Detected_On_Layer_B_s>> xzb1", "!(Position_x_Detected_On_Layer_B_s==0 && Position_z_Detected_On_Layer_B_s==0)", "COLZ");
    
    xza1->SetStats(0);
    xzb1->SetStats(0);

 
    xzb1->GetXaxis()->SetTitle("Posición X [cm]");
    xzb1->GetYaxis()->SetTitle("Posición Z [cm]");

    xzb1->Draw("COLZ");
    xza1->Draw("SAME COLZ");
    

    std::vector<TLine*> lines;
    std::vector<TLine*> hlines;

    Double_t x_start = -51.019;
    Double_t y_start = -51.019;
    Double_t x_end = x_start + 5.102 * 20;  // hasta la línea 21
    Double_t y_end = y_start + 5.102 * 20;  // hasta la línea 21
    
    Double_t y_min = -55; 
    Double_t y_max =  55;  

    Double_t x_min = -55;  
    Double_t x_max =  55;
    
    for (int i = 0; i < 21; ++i) {
        Double_t x = x_start + i * 5.102;
        TLine* line = new TLine(x, y_min, x, y_max);
        line->SetLineColor(kBlue+2);
        line->SetLineStyle(2);
        line->SetLineWidth(2);
        line->Draw("SAME");
        lines.push_back(line);  // guardarlas si quieres manipularlas luego
    }

    for (int i = 0; i < 21; ++i) {
        Double_t y = y_start + i * 5.102;
        TLine* hline = new TLine(x_min, y, x_max, y);
        hline->SetLineColor(kBlue+2);     // Color diferente a las verticales
        hline->SetLineStyle(2);           // Línea punteada
        hline->SetLineWidth(2);
        hline->Draw("SAME");
        hlines.push_back(hline);
    }


// ================================================================|  ENERGY TO GET SIGMAS |===================================================
// (20)  edep en capa A
TCanvas *canvas_41 = new TCanvas("Energy_Deposition_A", "Histogram Total energy deposition ", 1600, 1200);
TH1D *graph_41= new TH1D("Total_energy_deposition_A_sec", "Total energy deposition in A by sec", 92, 0,9);

graph_41->SetLineColor(kRed+1);
graph_41->SetFillColor(kRed);
graph_41->SetFillStyle(3001);


for (Long64_t i = 0; i < nEntries; ++i) {
    tree->GetEntry(i);
    if (total_edep_sec_A > 0 ){
   graph_41->Fill(total_edep_sec_A);  
    }   
}
graph_41->SetTitle("Energia total depositada en el módulo en capa A por secundarias - Absorbedor 70 cm - Gap 20 cm - 3 Fibras Muones");
graph_41->GetXaxis()->SetTitle("Energia [MeV]");
graph_41->GetYaxis()->SetTitle("Entradas");

graph_41->Draw("HIST");


// Cálculo del promedio y desviación estándar
    double mean = graph_41->GetMean();
    double stddev = graph_41->GetStdDev();

    // Líneas verticales
    double yMax = graph_41->GetMaximum();
    TLine *line_mean = new TLine(mean, 0, mean, yMax);
    line_mean->SetLineColor(kBlue);
    line_mean->SetLineWidth(2);
    line_mean->SetLineStyle(2);
    line_mean->Draw("same");

    // 1 sigma
    TLine *line_m1 = new TLine(mean - stddev, 0, mean - stddev, yMax);
    TLine *line_p1 = new TLine(mean + stddev, 0, mean + stddev, yMax);
    line_m1->SetLineColor(kGreen+2);
    line_p1->SetLineColor(kGreen+2);
    line_m1->SetLineWidth(2);
    line_p1->SetLineWidth(2);
    line_m1->SetLineStyle(2);
    line_p1->SetLineStyle(2);
    line_m1->Draw("same");
    line_p1->Draw("same");

    // 2 sigma
    TLine *line_m2 = new TLine(mean - 2*stddev, 0, mean - 2*stddev, yMax);
    TLine *line_p2 = new TLine(mean + 2*stddev, 0, mean + 2*stddev, yMax);
    line_m2->SetLineColor(kOrange+7);
    line_p2->SetLineColor(kOrange+7);
    line_m2->SetLineWidth(2);
    line_p2->SetLineWidth(2);
    line_m2->SetLineStyle(2);
    line_p2->SetLineStyle(2);
    line_m2->Draw("same");
    line_p2->Draw("same");

    // Entradas dentro de ±1σ y ±2σ
    int totalEntries = graph_41->GetEntries();
    int entries_1sigma = graph_41->Integral(graph_41->FindBin(mean - stddev), graph_41->FindBin(mean + stddev));
    int entries_2sigma = graph_41->Integral(graph_41->FindBin(mean - 2*stddev), graph_41->FindBin(mean + 2*stddev));

    double perc_1sigma = 100.0 * entries_1sigma / totalEntries;
    double perc_2sigma = 100.0 * entries_2sigma / totalEntries;

    // Mostrar estadísticas
    TPaveText *pave = new TPaveText(0.6, 0.6, 0.89, 0.89, "NDC");
    pave->SetFillColor(0);
    pave->SetBorderSize(1);
    pave->SetTextFont(42);
    pave->AddText(Form("Mean = %.3f MeV", mean));
    pave->AddText(Form("Sigma = %.3f MeV", stddev));
    pave->AddText(Form("2*Sigma = %.3f MeV", 2*stddev));
    pave->AddText(Form("%% in [Mean±1#sigma]: %.1f%%", perc_1sigma));
    pave->AddText(Form("%% in [Mean±2#sigma]: %.1f%%", perc_2sigma));
    pave->Draw();

    canvas_41->SetGrid();
    canvas_41->Update();
    canvas_41->SaveAs("figures_gap_mu_second/EdepA_20gap_muSec.png");


// (21) Edep capa B
TCanvas *canvas_42 = new TCanvas("Energy_Deposition_B", "Histogram Total energy deposition ", 1600, 1200);
TH1D *graph_42= new TH1D("Total_energy_deposition_B_sec", "Total energy deposition in B by sec", 92, 0,12);

graph_42->SetLineColor(kRed+1);
graph_42->SetFillColor(kRed);
graph_42->SetFillStyle(3001);


for (Long64_t i = 0; i < nEntries; ++i) {
    tree->GetEntry(i);
    if (total_edep_sec_B > 0 ){
   graph_42->Fill(total_edep_sec_B);  
    }   
}
graph_42->SetTitle("Energia total depositada en el módulo en capa B por secundarias - Absorbedor 70 cm - Gap 20 cm - 3 Fibras Muones");
graph_42->GetXaxis()->SetTitle("Energia [MeV]");
graph_42->GetYaxis()->SetTitle("Entradas");

graph_42->Draw("HIST");


// Cálculo del promedio y desviación estándar
    double mean_B = graph_42->GetMean();
    double stddev_B = graph_42->GetStdDev();

    // Líneas verticales
    double yMax_B = graph_42->GetMaximum();
    TLine *line_mean_B = new TLine(mean_B, 0, mean_B, yMax_B);
    line_mean_B->SetLineColor(kBlue);
    line_mean_B->SetLineWidth(2);
    line_mean_B->SetLineStyle(2);
    line_mean_B->Draw("same");

    // 1 sigma
    TLine *line_m1_B = new TLine(mean_B - stddev_B, 0, mean_B - stddev_B, yMax_B);
    TLine *line_p1_B = new TLine(mean_B + stddev_B, 0, mean_B + stddev_B, yMax_B);
    line_m1_B->SetLineColor(kGreen+2);
    line_p1_B->SetLineColor(kGreen+2);
    line_m1_B->SetLineWidth(2);
    line_p1_B->SetLineWidth(2);
    line_m1_B->SetLineStyle(2);
    line_p1_B->SetLineStyle(2);
    line_m1_B->Draw("same");
    line_p1_B->Draw("same");

    // 2 sigma
    TLine *line_m2_B = new TLine(mean_B - 2*stddev_B, 0, mean_B - 2*stddev_B, yMax_B);
    TLine *line_p2_B = new TLine(mean_B + 2*stddev_B, 0, mean_B + 2*stddev_B, yMax_B);
    line_m2_B->SetLineColor(kOrange+7);
    line_p2_B->SetLineColor(kOrange+7);
    line_m2_B->SetLineWidth(2);
    line_p2_B->SetLineWidth(2);
    line_m2_B->SetLineStyle(2);
    line_p2_B->SetLineStyle(2);
    line_m2_B->Draw("same");
    line_p2_B->Draw("same");

    // Entradas dentro de ±1σ y ±2σ
    int totalEntries_B = graph_42->GetEntries();
    int entries_1sigma_B = graph_42->Integral(graph_42->FindBin(mean_B - stddev_B), graph_42->FindBin(mean_B + stddev_B));
    int entries_2sigma_B = graph_42->Integral(graph_42->FindBin(mean_B - 2*stddev_B), graph_42->FindBin(mean_B + 2*stddev_B));

    double perc_1sigma_B = 100.0 * entries_1sigma_B / totalEntries_B;
    double perc_2sigma_B = 100.0 * entries_2sigma_B / totalEntries_B;

    // Mostrar estadísticas
    TPaveText *pave_B = new TPaveText(0.6, 0.6, 0.89, 0.89, "NDC");
    pave_B->SetFillColor(0);
    pave_B->SetBorderSize(1);
    pave_B->SetTextFont(42);
    pave_B->AddText(Form("Mean = %.3f MeV", mean_B));
    pave_B->AddText(Form("Sigma = %.3f MeV", stddev_B));
    pave_B->AddText(Form("2*Sigma = %.3f MeV", 2*stddev_B));
    pave_B->AddText(Form("%% in [Mean±1#sigma]: %.1f%%", perc_1sigma_B));
    pave_B->AddText(Form("%% in [Mean±2#sigma]: %.1f%%", perc_2sigma_B));
    pave_B->Draw();

    canvas_42->SetGrid();
    canvas_42->Update();
    canvas_42->SaveAs("figures_gap_mu_second/EdepB_20gap_muSec.png");




// (2)   p_t VS  Energy Loss in layer A (TH2D) 
TCanvas* canva_bethe_mu_si_A = new TCanvas("canva_4", "Transverse Momentum [GeV] vs Total Energy Deposition by secondaries A[MeV] with Absorber for Muons for layer A", 1600, 1200);
TH2D *edepmuon_abs_A = new TH2D("edepmuon_abs_A", "Muons Transverse Momentun [GeV] vs Total Deposited Energy  by secondaries A [MeV] for Muons with absorber for layer A",250, 0.1, 2.5, 250, 0, 6);
tree->Draw("Total_Edep_A_sec:P_t>>edepmuon_abs_A", "Total_Edep_A_sec > 0","COLZ");

edepmuon_abs_A->SetTitle("Momento transverso de particulas [GeV/c] vs Energia total depositada en capa A por secudarias [MeV] Absorber 70 cm - Gap 20 cm - 3 Fibras  Muones");
edepmuon_abs_A->GetXaxis()->SetTitle("Momento transverso de particulas [GeV/c]");
edepmuon_abs_A->GetYaxis()->SetTitle("Energia total depositada por secundarias en A [MeV]");
edepmuon_abs_A->SetStats(0);

TPaveText *pave_ptA = new TPaveText(0.60, 0.80, 0.88, 0.88, "NDC"); 
pave_ptA->SetFillColor(0);
pave_ptA->SetBorderSize(1);
pave_ptA->SetTextFont(42);
pave_ptA->SetTextSize(0.03);
pave_ptA->AddText(Form("Media en Y = %.3f MeV", mean));
pave_ptA->AddText(Form("Sigma = %.3f MeV", stddev));

canva_bethe_mu_si_A->SetGrid();
edepmuon_abs_A->Draw("COLZ");
pave_ptA->Draw();
canva_bethe_mu_si_A->Update();
canva_bethe_mu_si_A->Draw();



// (3)   p_t VS  Energy Loss in layer B (TH2D) 
TCanvas* canva_bethe_mu_si_B = new TCanvas("canva_6", "Transverse Momentum [GeV] vs Total Energy Deposition by secondaries B[MeV] with Absorber for Muons for layer B", 1600, 1200);
TH2D *edepmuon_abs_B = new TH2D("edepmuon_abs_B", "Muons Transverse Momentun [GeV] vs Total Deposited Energy by secondaries B[MeV] for Muons with absorber for layer B",250, 0.1, 2.5, 250, 0, 6.5);
tree->Draw("Total_Edep_B_sec:P_t>>edepmuon_abs_B", "Total_Edep_B_sec > 0","COLZ");

edepmuon_abs_B->SetTitle("Momento transverso de particulas [GeV/c] vs Energia total depositada en capa B por secudarias [MeV] Absorber 70 cm - Gap 20 cm - 3 Fibras  Muones");
edepmuon_abs_B->GetXaxis()->SetTitle("Momento transverso de particulas [GeV/c]");
edepmuon_abs_B->GetYaxis()->SetTitle("Energia total depositada por secundarias en B [MeV]");
edepmuon_abs_B->SetStats(0);

TPaveText *pave_ptB = new TPaveText(0.60, 0.80, 0.88, 0.88, "NDC"); 
pave_ptB->SetFillColor(0);
pave_ptB->SetBorderSize(1);
pave_ptB->SetTextFont(42);
pave_ptB->SetTextSize(0.03);
pave_ptB->AddText(Form("Media en Y = %.3f MeV", mean_B));
pave_ptB->AddText(Form("Sigma = %.3f MeV", stddev_B));

canva_bethe_mu_si_B->SetGrid();
edepmuon_abs_B->Draw("COLZ");
pave_ptB->Draw();
canva_bethe_mu_si_B->Update();
canva_bethe_mu_si_B->Draw();














// (22) Edep total 
TCanvas *canvas_43 = new TCanvas("Energy_Deposition", "Histogram Total energy deposition ", 1600, 1200);
TH1D *graph_43= new TH1D("Total_energy_deposition_sec", "Total energy deposition by sec", 92, 0,31);

graph_43->SetLineColor(kRed+1);
graph_43->SetFillColor(kRed);
graph_43->SetFillStyle(3001);


for (Long64_t i = 0; i < nEntries; ++i) {
    tree->GetEntry(i);
    if (total_edep_sec > 0 ){
   graph_43->Fill(total_edep_sec);  
    }   
}
graph_43->SetTitle("Energia total depositada en el modulo por secundarias - Absorbedor 70 cm - Gap 20 cm - 3 Fibras Muones");
graph_43->GetXaxis()->SetTitle("Energia [MeV]");
graph_43->GetYaxis()->SetTitle("Entradas");

graph_43->Draw("HIST");


// Cálculo del promedio y desviación estándar
    double mean_T = graph_43->GetMean();
    double stddev_T = graph_43->GetStdDev();

    // Líneas verticales
    double yMax_T = graph_43->GetMaximum();
    TLine *line_mean_T = new TLine(mean_T, 0, mean_T, yMax_T);
    line_mean_T->SetLineColor(kBlue);
    line_mean_T->SetLineWidth(2);
    line_mean_T->SetLineStyle(2);
    line_mean_T->Draw("same");

    // 1 sigma
    TLine *line_m1_T = new TLine(mean_T - stddev_T, 0, mean_T - stddev_T, yMax_T);
    TLine *line_p1_T = new TLine(mean_T + stddev_T, 0, mean_T + stddev_T, yMax_T);
    line_m1_T->SetLineColor(kGreen+2);
    line_p1_T->SetLineColor(kGreen+2);
    line_m1_T->SetLineWidth(2);
    line_p1_T->SetLineWidth(2);
    line_m1_T->SetLineStyle(2);
    line_p1_T->SetLineStyle(2);
    line_m1_T->Draw("same");
    line_p1_T->Draw("same");

    // 2 sigma
    TLine *line_m2_T = new TLine(mean_T - 2*stddev_T, 0, mean_T - 2*stddev_T, yMax_T);
    TLine *line_p2_T = new TLine(mean_T + 2*stddev_T, 0, mean_T + 2*stddev_T, yMax_T);
    line_m2_T->SetLineColor(kOrange+7);
    line_p2_T->SetLineColor(kOrange+7);
    line_m2_T->SetLineWidth(2);
    line_p2_T->SetLineWidth(2);
    line_m2_T->SetLineStyle(2);
    line_p2_T->SetLineStyle(2);
    line_m2_T->Draw("same");
    line_p2_T->Draw("same");

    // Entradas dentro de ±1σ y ±2σ
    int totalEntries_T = graph_43->GetEntries();
    int entries_1sigma_T = graph_43->Integral(graph_43->FindBin(mean_T - stddev_T), graph_43->FindBin(mean_T + stddev_T));
    int entries_2sigma_T = graph_43->Integral(graph_43->FindBin(mean_T - 2*stddev_T), graph_43->FindBin(mean_T + 2*stddev_T));

    double perc_1sigma_T = 100.0 * entries_1sigma_T / totalEntries_T;
    double perc_2sigma_T = 100.0 * entries_2sigma_T / totalEntries_T;

    // Mostrar estadísticas
    TPaveText *pave_T = new TPaveText(0.6, 0.6, 0.89, 0.89, "NDC");
    pave_T->SetFillColor(0);
    pave_T->SetBorderSize(1);
    pave_T->SetTextFont(42);
    pave_T->AddText(Form("Mean = %.3f MeV", mean_T));
    pave_T->AddText(Form("Sigma = %.3f MeV", stddev_T));
    pave_T->AddText(Form("2*Sigma = %.3f MeV", 2*stddev_T));
    pave_T->AddText(Form("%% in [Mean±1#sigma]: %.1f%%", perc_1sigma_T));
    pave_T->AddText(Form("%% in [Mean±2#sigma]: %.1f%%", perc_2sigma_T));
    pave_T->Draw();

    canvas_43->SetGrid();
    canvas_43->Update();

// () ======================================================== EFF WITH SIGMAS EDEP ============================================


// -------------------------------------  (24) NOMBRE DE LAS PARTÍCULAS  --------------------------------

/*TCanvas *canvas_names = new TCanvas("canvas_names", "Names of particles secondaries ", 1600, 1200);
TH1F *graph_names= new TH1F("Names_of_particles", "Nombre de las partículas que interactuaron", 2, 0,2);

graph_names->SetLineColor(kPink-3);
graph_names->SetFillColor(kPink-1);
graph_names->SetFillStyle(3001);

    //map<string, int> particleIndex;
    //int currentIndex = 1;
    map<string, int> particleCount;
    vector<string> particleNames;

for (Long64_t i = 0; i < nEntries_2; ++i) {
    tree2->GetEntry(i);

            if (!name_sec_A.empty() && name_sec_A != "none" && name_sec_A != "N/A") {
            if (particleCount.find(name_sec_A) == particleCount.end()) {
                particleCount[name_sec_A] = 0;
                particleNames.push_back(name_sec_A);
                //cout << "Partícula única encontrada en A: " << name_sec_A << endl;
            }
        }
      
}


graph_names->SetStats(0);
graph_names->SetTitle("Particulas secundarias - Absorbedor 70 cm - Gap 20 cm - 3 Fibras Muones");
graph_names->GetXaxis()->SetTitle("Particulas");
graph_names->GetYaxis()->SetTitle("Frecuencia");
graph_names->LabelsOption("v");  
graph_names->Draw("HIST");


    canvas_names->SetGrid();
    canvas_names->Update();*/





}
