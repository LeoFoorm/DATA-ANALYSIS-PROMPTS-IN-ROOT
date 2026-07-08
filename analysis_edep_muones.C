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

void analysis_edep_muones()
{

 TFile *file = TFile::Open("mu_Abs70_Gap20_Angle_3F_.root", "READ");
 TTree *tree = (TTree *)file->Get("Edep");


TFile *file2 = TFile::Open("mu_Abs70_Gap10_Angle_3F.root", "READ");
 TTree *tree2 = (TTree *)file2->Get("Edep");
 

  TFile *file3 = TFile::Open("mu_Abs70_Gap0_Angle_3F.root", "READ");
 TTree *tree3 = (TTree *)file3->Get("Edep");


  TFile *file4 = TFile::Open("pi_Abs70_Gap20_Angle_3F.root", "READ");
 TTree *tree4 = (TTree *)file4->Get("Edep");


TFile *file5 = TFile::Open("pi_Abs70_Gap10_Angle_3F.root", "READ");
 TTree *tree5 = (TTree *)file5->Get("Edep");
 

  TFile *file6 = TFile::Open("pi_Abs70_Gap0_Angle_3F.root", "READ");
 TTree *tree6 = (TTree *)file6->Get("Edep");

int Hit = 0;
int Hit2 = 0;
int Hit3 = 0;
int Hit4 = 0;
int Hit5 = 0;
int Hit6 = 0;

Double_t p_t = 0.0;
Double_t p_t2 = 0.0;
Double_t p_t3 = 0.0;
Double_t p_t4 = 0.0;
Double_t p_t5 = 0.0;
Double_t p_t6 = 0.0;

 Double_t total_energy_deposition = 0.0;
 Double_t total_energy_deposition2 = 0.0;
 Double_t total_energy_deposition3 = 0.0;

 Double_t total_energy_deposition4 = 0.0;
 Double_t total_energy_deposition5 = 0.0;
 Double_t total_energy_deposition6 = 0.0;


Double_t total_edep_layer_A = 0.0;
Double_t total_edep_layer_B = 0.0;

Double_t total_edep_layer_A2 = 0.0;
Double_t total_edep_layer_B2 = 0.0;

Double_t total_edep_layer_A3 = 0.0;
Double_t total_edep_layer_B3 = 0.0;

Double_t total_edep_layer_A4 = 0.0;
Double_t total_edep_layer_B4 = 0.0;

Double_t total_edep_layer_A5 = 0.0;
Double_t total_edep_layer_B5 = 0.0;

Double_t total_edep_layer_A6 = 0.0;
Double_t total_edep_layer_B6 = 0.0;

Double_t total_edep_sec = 0.0;
Double_t total_edep_sec2 = 0.0;
Double_t total_edep_sec3 = 0.0;
Double_t total_edep_sec4 = 0.0;
Double_t total_edep_sec5 = 0.0;
Double_t total_edep_sec6 = 0.0;

Double_t edep_sec_A = 0.0;
Double_t edep_sec_B = 0.0;
Double_t edep_sec_A2 = 0.0;
Double_t edep_sec_B2 = 0.0;
Double_t edep_sec_A3 = 0.0;
Double_t edep_sec_B3 = 0.0;
Double_t edep_sec_A4 = 0.0;
Double_t edep_sec_B4 = 0.0;
Double_t edep_sec_A5 = 0.0;
Double_t edep_sec_B5 = 0.0;
Double_t edep_sec_A6 = 0.0;
Double_t edep_sec_B6 = 0.0;


tree->SetBranchAddress("HIT_particle_passed_both_layers", &Hit);
tree2->SetBranchAddress("HIT_particle_passed_both_layers", &Hit2);
tree3->SetBranchAddress("HIT_particle_passed_both_layers", &Hit3);
tree4->SetBranchAddress("HIT_particle_passed_both_layers", &Hit4);
tree5->SetBranchAddress("HIT_particle_passed_both_layers", &Hit5);
tree6->SetBranchAddress("HIT_particle_passed_both_layers", &Hit6);

    tree->SetBranchAddress("P_t", &p_t);
    tree2->SetBranchAddress("P_t", &p_t2); 
    tree3->SetBranchAddress("P_t", &p_t3);
    tree4->SetBranchAddress("P_t", &p_t4);
    tree5->SetBranchAddress("P_t", &p_t5); 
    tree6->SetBranchAddress("P_t", &p_t6);  


//================ TOTAL PER LAYER ==========================
    tree->SetBranchAddress("total_edep_on_A", &total_edep_layer_A);
    tree->SetBranchAddress("total_edep_on_B", &total_edep_layer_B);

    tree2->SetBranchAddress("total_edep_on_A", &total_edep_layer_A2);
    tree2->SetBranchAddress("total_edep_on_B", &total_edep_layer_B2);

    tree3->SetBranchAddress("total_edep_on_A", &total_edep_layer_A3);
    tree3->SetBranchAddress("total_edep_on_B", &total_edep_layer_B3);

    tree4->SetBranchAddress("total_edep_on_A", &total_edep_layer_A4);
    tree4->SetBranchAddress("total_edep_on_B", &total_edep_layer_B4);

    tree5->SetBranchAddress("total_edep_on_A", &total_edep_layer_A5);
    tree5->SetBranchAddress("total_edep_on_B", &total_edep_layer_B5);

    tree6->SetBranchAddress("total_edep_on_A", &total_edep_layer_A6);
    tree6->SetBranchAddress("total_edep_on_B", &total_edep_layer_B6);


//================ TOTAL  ==========================
    tree->SetBranchAddress("Total_Energy_Deposition", &total_energy_deposition);
    tree2->SetBranchAddress("Total_Energy_Deposition", &total_energy_deposition2);
    tree3->SetBranchAddress("Total_Energy_Deposition", &total_energy_deposition3);
    tree4->SetBranchAddress("Total_Energy_Deposition", &total_energy_deposition4);
    tree5->SetBranchAddress("Total_Energy_Deposition", &total_energy_deposition5);
    tree6->SetBranchAddress("Total_Energy_Deposition", &total_energy_deposition6);




    tree->SetBranchAddress("total_edep_sec_aprticles", &total_edep_sec);
    tree2->SetBranchAddress("total_edep_sec_aprticles", &total_edep_sec2);
    tree3->SetBranchAddress("total_edep_sec_aprticles", &total_edep_sec3);
    tree4->SetBranchAddress("total_edep_sec_aprticles", &total_edep_sec4);
    tree5->SetBranchAddress("total_edep_sec_aprticles", &total_edep_sec5);
    tree6->SetBranchAddress("total_edep_sec_aprticles", &total_edep_sec6);


    tree->SetBranchAddress("Total_Edep_A_sec", &edep_sec_A);
    tree->SetBranchAddress("Total_Edep_B_sec", &edep_sec_B);
    tree2->SetBranchAddress("Total_Edep_A_sec", &edep_sec_A2);
    tree2->SetBranchAddress("Total_Edep_B_sec", &edep_sec_B2);
    tree3->SetBranchAddress("Total_Edep_A_sec", &edep_sec_A3);
    tree3->SetBranchAddress("Total_Edep_B_sec", &edep_sec_B3);
    tree4->SetBranchAddress("Total_Edep_A_sec", &edep_sec_A4);
    tree4->SetBranchAddress("Total_Edep_B_sec", &edep_sec_B4);
    tree5->SetBranchAddress("Total_Edep_A_sec", &edep_sec_A5);
    tree5->SetBranchAddress("Total_Edep_B_sec", &edep_sec_B5);
    tree6->SetBranchAddress("Total_Edep_A_sec", &edep_sec_A6);
    tree6->SetBranchAddress("Total_Edep_B_sec", &edep_sec_B6);



Long64_t nEntries = tree->GetEntries(); 
Long64_t nEntries2 = tree2->GetEntries(); 
Long64_t nEntries3 = tree3->GetEntries();
Long64_t nEntries4 = tree4->GetEntries(); 
Long64_t nEntries5 = tree5->GetEntries(); 
Long64_t nEntries6 = tree6->GetEntries();  








 //(1) Deposición de energía en ambas capas para gap 20 vs 10 vs 0
TCanvas *canvas_1 = new TCanvas("Energy_Deposition", "Histogram Total energy deposition in gaps", 1600, 1200);
canvas_1->cd();


//(1)
TH1D *graph_41= new TH1D("Total_energy_deposition_20", "Total energy deposition gap 20", 92, 0, 26);

graph_41->SetLineColor(kRed+1);
graph_41->SetFillColor(kRed);
graph_41->SetFillStyle(3001);


for (Long64_t i = 0; i < nEntries; ++i) {
    tree->GetEntry(i);
    if (total_energy_deposition > 0 ){
   graph_41->Fill(total_energy_deposition);  
    }   
}
graph_41->SetTitle("Energia total depositada en el modulo - Absorbedor 70 cm - los 3 gaps - 3 Fibras Muones");
graph_41->GetXaxis()->SetTitle("Energia [MeV]");
graph_41->GetYaxis()->SetTitle("Entradas");
graph_41->SetStats(0);

graph_41->Draw("HIST");


//(2)
TH1D *graph_42= new TH1D("Total_energy_deposition_10", "Total energy deposition gap 10 ", 92, 0, 20.5);

graph_42->SetLineColor(kBlue+2);
graph_42->SetFillColor(kBlue-3);
graph_42->SetFillStyle(3006);


for (Long64_t i = 0; i < nEntries2; ++i) {
    tree2->GetEntry(i);
    if (total_energy_deposition2 > 0 ){
   graph_42->Fill(total_energy_deposition2);  
    }   
}

graph_42->Draw("HIST SAME");

//(3)
TH1D *graph_43= new TH1D("Total_energy_deposition_0", "Total energy deposition gap 0 ", 92, 0, 26);

graph_43->SetLineColor(kGreen+3);
graph_43->SetFillColor(kGreen-2);
graph_43->SetFillStyle(3007);


for (Long64_t i = 0; i < nEntries3; ++i) {
    tree3->GetEntry(i);
    if (total_energy_deposition3 > 0 ){
   graph_43->Fill(total_energy_deposition3);  
    }   
}

graph_43->Draw("HIST SAME");

    double mean1 = graph_41->GetMean();
    double stddev1 = graph_41->GetStdDev();
    Long64_t entries1mu = graph_41->GetEntries();

    double mean2 = graph_42->GetMean();
    double stddev2 = graph_42->GetStdDev();
    Long64_t entries2mu = graph_42->GetEntries();

    double mean3 = graph_43->GetMean();
    double stddev3 = graph_43->GetStdDev();
    Long64_t entries3mu = graph_43->GetEntries();

auto legend = new TLegend(0.5, 0.7, 0.9, 0.9);
legend->AddEntry(graph_41, Form("Gap 20 cm | prom = %.2f MeV | #sigma =  %.2f | evts:  %lld", mean1,stddev1,entries1mu ), "f");
legend->AddEntry(graph_42, Form("Gap 10 cm | prom = %.2f MeV | #sigma =  %.2f | evts:  %lld", mean2,stddev2,entries2mu), "f");
legend->AddEntry(graph_43, Form("Gap 0 cm  | prom = %.2f MeV | #sigma =  %.2f | evts:  %lld", mean3,stddev2,entries3mu), "f");
legend->AddEntry((TObject*)0, "p_{T} del #mu [0.1 , 2.5] GeV/c", "");
legend->SetBorderSize(1);
legend->SetFillStyle(1001);
legend->SetFillColor(kWhite);
legend->SetTextSize(0.02);    
legend->SetTextFont(42); 
legend->Draw();


canvas_1->SetGrid();
canvas_1->Update();







 //(2) Deposición de energía en capa B para gap 20 vs 10 vs 0
TCanvas *canvas_2 = new TCanvas("Energy_Deposition_B", "Histogram Total energy deposition in gaps in B", 1600, 1200);
canvas_2->cd();


//(1)
TH1D *graph_1= new TH1D("Total_energy_deposition_20_B", "Total energy deposition gap 20 B", 92, 0, 18);

graph_1->SetLineColor(kRed+1);
graph_1->SetFillColor(kRed);
graph_1->SetFillStyle(3001);


for (Long64_t i = 0; i < nEntries; ++i) {
    tree->GetEntry(i);
    if (total_edep_layer_B > 0 ){
   graph_1->Fill(total_edep_layer_B);  
    }   
}
graph_1->SetTitle("Energia total depositada en el modulo en capa B - Absorbedor 70 cm - los 3 gaps - 3 Fibras Muones");
graph_1->GetXaxis()->SetTitle("Energia [MeV]");
graph_1->GetYaxis()->SetTitle("Entradas");
graph_1->SetStats(0);

graph_1->Draw("HIST");


//(2)
TH1D *graph_2= new TH1D("Total_energy_deposition_10_B", "Total energy deposition gap 10 B ", 92, 0, 15);

graph_2->SetLineColor(kBlue+2);
graph_2->SetFillColor(kBlue-3);
graph_2->SetFillStyle(3006);


for (Long64_t i = 0; i < nEntries2; ++i) {
    tree2->GetEntry(i);
    if (total_edep_layer_B2 > 0 ){
   graph_2->Fill(total_edep_layer_B2);  
    }   
}

graph_2->Draw("HIST SAME");

//(3)
TH1D *graph_3= new TH1D("Total_energy_deposition_0_B", "Total energy deposition gap 0 B ", 92, 0, 12.5);

graph_3->SetLineColor(kGreen+3);
graph_3->SetFillColor(kGreen-2);
graph_3->SetFillStyle(3007);


for (Long64_t i = 0; i < nEntries3; ++i) {
    tree3->GetEntry(i);
    if (total_edep_layer_B3 > 0 ){
   graph_3->Fill(total_edep_layer_B3);  
    }   
}

graph_3->Draw("HIST SAME");

    double mean1B = graph_1->GetMean();
    double stddev1B = graph_1->GetStdDev();
    Long64_t entries1muB = graph_1->GetEntries();

    double mean2B = graph_2->GetMean();
    double stddev2B = graph_2->GetStdDev();
    Long64_t entries2muB = graph_2->GetEntries();

    double mean3B = graph_3->GetMean();
    double stddev3B = graph_3->GetStdDev();
    Long64_t entries3muB = graph_3->GetEntries();

auto legend2 = new TLegend(0.5, 0.7, 0.9, 0.9);
legend2->AddEntry(graph_1, Form("Gap 20 cm | prom = %.2f MeV | #sigma =  %.2f | evts:  %lld", mean1B,stddev1B,entries1muB), "f");
legend2->AddEntry(graph_2, Form("Gap 10 cm | prom = %.2f MeV | #sigma =  %.2f | evts:  %lld", mean2B,stddev2B,entries2muB), "f");
legend2->AddEntry(graph_3, Form("Gap 0 cm | prom = %.2f MeV | #sigma =  %.2f | evts:  %lld", mean3B,stddev3B,entries3muB), "f");
legend2->AddEntry((TObject*)0, "p_{T} del #mu [0.1 , 2.5] GeV/c", "");
legend2->SetBorderSize(1);
legend2->SetFillStyle(1001);
legend2->SetFillColor(kWhite);
legend2->SetTextSize(0.02);    
legend2->SetTextFont(42); 
legend2->Draw();


canvas_2->SetGrid();
canvas_2->Update();






//(3) CAPA A

TCanvas *canvas_3 = new TCanvas("Energy_Deposition_A", "Histogram Total energy deposition in gaps in A", 1600, 1200);
canvas_3->cd();


//(1)
TH1D *graph_4 = new TH1D("Total_energy_deposition_20_A", "Total energy deposition gap 20 A", 92, 0, 14.5);

graph_4->SetLineColor(kRed+1);
graph_4->SetFillColor(kRed);
graph_4->SetFillStyle(3001);


for (Long64_t i = 0; i < nEntries; ++i) {
    tree->GetEntry(i);
    if (total_edep_layer_A > 0 ){
   graph_4->Fill(total_edep_layer_A);  
    }   
}
graph_4->SetTitle("Energia total depositada en el modulo en capa A - Absorbedor 70 cm - los 3 gaps - 3 Fibras Muones");
graph_4->GetXaxis()->SetTitle("Energia [MeV]");
graph_4->GetYaxis()->SetTitle("Entradas");
graph_4->SetStats(0);

graph_4->Draw("HIST");


//(2)
TH1D *graph_5 = new TH1D("Total_energy_deposition_10_A", "Total energy deposition gap 10 A ", 92, 0, 13.5);

graph_5->SetLineColor(kBlue+2);
graph_5->SetFillColor(kBlue-3);
graph_5->SetFillStyle(3006);


for (Long64_t i = 0; i < nEntries2; ++i) {
    tree2->GetEntry(i);
    if (total_edep_layer_A2 > 0 ){
   graph_5->Fill(total_edep_layer_A2);  
    }   
}

graph_5->Draw("HIST SAME");

//(3)
TH1D *graph_6 = new TH1D("Total_energy_deposition_0_A", "Total energy deposition gap 0 A ", 92, 0, 17.5);

graph_6->SetLineColor(kGreen+3);
graph_6->SetFillColor(kGreen-2);
graph_6->SetFillStyle(3007);


for (Long64_t i = 0; i < nEntries3; ++i) {
    tree3->GetEntry(i);
    if (total_edep_layer_A3 > 0 ){
   graph_6->Fill(total_edep_layer_A3);  
    }   
}

graph_6->Draw("HIST SAME");

    double mean1A = graph_4->GetMean();
    //double stddev1A = graph_1->GetStdDev();

    double mean2A = graph_5->GetMean();
    //double stddev2A = graph_2->GetStdDev();

    double mean3A = graph_6->GetMean();
    //double stddev3A = graph_3->GetStdDev();

auto legend3 = new TLegend(0.65, 0.7, 0.88, 0.88);
legend3->AddEntry(graph_1, Form("Gap 20 cm  (promedio = %.2f MeV)", mean1A), "f");
legend3->AddEntry(graph_2, Form("Gap 10 cm  (promedio = %.2f MeV)", mean2A), "f");
legend3->AddEntry(graph_3, Form("Gap 0 cm   (promedio = %.2f MeV)", mean3A), "f");
legend3->AddEntry((TObject*)0, "p_{T} del #mu [0.1 , 2.5] GeV/c", "");
legend3->SetBorderSize(0);
legend3->SetFillStyle(0);
legend3->Draw();


canvas_3->SetGrid();
canvas_3->Update();







//(4) HITS

TCanvas *canvas_hit = new TCanvas("hits", "Histogram gits per gap", 1600, 1200);
canvas_hit->cd();


//(1)
TH1D *graph_h1 = new TH1D("hits_20", "hits gap 20", 2, 0, 2);

graph_h1->SetLineColor(kGreen+4);
graph_h1->SetFillColor(kGreen-2);
graph_h1->SetFillStyle(3006);



    for (Long64_t i = 0; i < nEntries; ++i) {
       tree->GetEntry(i);
       graph_h1->Fill(Hit);    
    }

graph_h1->SetTitle("Hits en ambas capas - Absorbedor 70 cm - los 3 gaps - 3 Fibras Muones");
graph_h1->GetXaxis()->SetTitle("Hits");
graph_h1->GetYaxis()->SetTitle("Entradas");
graph_h1->SetStats(0);

graph_h1->Draw("HIST");


//(2)
TH1D *graph_h2 = new TH1D("hits_10", "hits gap 10 ", 2, 0, 2);

graph_h2->SetLineColor(kBlue+2);
graph_h2->SetFillColor(kBlue-3);
graph_h2->SetFillStyle(3007);


    for (Long64_t i = 0; i < nEntries2; ++i) {
       tree2->GetEntry(i);
       graph_h2->Fill(Hit2);    
    }

graph_h2->Draw("HIST SAME");

//(3)
TH1D *graph_h3 = new TH1D("hits_0", "Total energy deposition gap 0 A ", 2, 0, 2);

graph_h3->SetLineColor(kViolet+2);
graph_h3->SetFillColor(kViolet-9);
graph_h3->SetFillStyle(3004);


    for (Long64_t i = 0; i < nEntries3; ++i) {
       tree3->GetEntry(i);
       graph_h3->Fill(Hit3);    
    }

graph_h3->Draw("HIST SAME");

    double meanh1 = graph_h1->GetMean();    
    double meanh2 = graph_h2->GetMean();
    double meanh3 = graph_h3->GetMean();


auto legend4 = new TLegend(0.65, 0.7, 0.88, 0.88);
legend4->AddEntry((TObject*)0, "1 : Si hit, 0: No hit", "");
legend4->AddEntry(graph_h1, Form("Gap 20 cm  (promedio = %.2f hits)", meanh1), "f");
legend4->AddEntry(graph_h2, Form("Gap 10 cm  (promedio = %.2f hits)", meanh2), "f");
legend4->AddEntry(graph_h3, Form("Gap 0 cm   (promedio = %.2f hits)", meanh3), "f");
legend4->AddEntry((TObject*)0, "p_{T} del #mu [0.1 , 2.5] GeV/c", "");

legend4->SetBorderSize(0);
legend4->SetFillStyle(0);
legend4->Draw();


canvas_hit->SetGrid();
canvas_hit->Update();





//(5) Promedio edep en capa B
vector<int> momentumCounts(20, 0);                
vector<int> HitCounts(20, 0);
 vector<Double_t> edep_B(20, 0);

 vector<int> momentumCounts2(20, 0);                
vector<int> HitCounts2(20, 0);
 vector<Double_t> edep_B2(20, 0);

 vector<int> momentumCounts3(20, 0);                
vector<int> HitCounts3(20, 0);
 vector<Double_t> edep_B3(20, 0);

std::vector<double> momentumEdges = { 0.10, 0.22, 0.34, 0.46, 
    0.58, 0.7, 0.82, 0.94, 1.06, 1.18, 1.30, 1.42, 1.54, 1.66, 
    1.78, 1.9, 2.02, 2.14, 2.26, 2.38, 2.50};


for (Long64_t i = 0; i < nEntries; ++i) {
    tree->GetEntry(i);
    int momentumRange = -1;

     for (int j = 0; j < 20; ++j) {
        if (p_t >= momentumEdges[j] && p_t < momentumEdges[j+1]) {
            momentumRange = j;
            break;
            }}

        momentumCounts[momentumRange]++;
        edep_B[momentumRange] += total_edep_layer_B;
    if(Hit == 1){
        HitCounts[momentumRange]++;
    }
}

for (Long64_t i = 0; i < nEntries2; ++i) {
    tree2->GetEntry(i);
    int momentumRange = -1;

     for (int j = 0; j < 20; ++j) {
        if (p_t2 >= momentumEdges[j] && p_t2 < momentumEdges[j+1]) {
            momentumRange = j;
            break;
            }}

        momentumCounts2[momentumRange]++;
        edep_B2[momentumRange] += total_edep_layer_B2;
    if(Hit2 == 1){
        HitCounts2[momentumRange]++;
    }
}

for (Long64_t i = 0; i < nEntries3; ++i) {
    tree3->GetEntry(i);
    int momentumRange = -1;

     for (int j = 0; j < 20; ++j) {
        if (p_t3 >= momentumEdges[j] && p_t3 < momentumEdges[j+1]) {
            momentumRange = j;
            break;
            }}

        momentumCounts3[momentumRange]++;
        edep_B3[momentumRange] += total_edep_layer_B3;
    if(Hit3 == 1){
        HitCounts3[momentumRange]++;
    }
}

      
vector<Double_t> xValues;    

    for (size_t i = 0; i < HitCounts.size(); ++i) {
        Double_t momento = (i * 0.12) + 0.1 ;
        xValues.push_back(momento);
    }


vector<Double_t> yValues_mean_energy_B;
for (int i = 0; i < 20; ++i) {
        double avgEnergy_B = (HitCounts[i] > 0) ? edep_B[i] / HitCounts[i] : 0.0;
        yValues_mean_energy_B.push_back(avgEnergy_B);
    }

vector<Double_t> yValues_mean_energy_B2;
for (int i = 0; i < 20; ++i) {
        double avgEnergy_B2 = (HitCounts2[i] > 0) ? edep_B2[i] / HitCounts2[i] : 0.0;
        yValues_mean_energy_B2.push_back(avgEnergy_B2);
    }
vector<Double_t> yValues_mean_energy_B3;
for (int i = 0; i < 20; ++i) {
        double avgEnergy_B3 = (HitCounts3[i] > 0) ? edep_B3[i] / HitCounts3[i] : 0.0;
        yValues_mean_energy_B3.push_back(avgEnergy_B3);
    }



TCanvas* canvas_10 = new TCanvas("average_edep_canvas_10", "Average Energy Loss vs Transverse Momentum for muons with absorber  in Layer B", 1600, 1200);
    TGraph* graph_10 = new TGraph(xValues.size(), &xValues[0], &yValues_mean_energy_B[0]);
    TGraph* graph_102 = new TGraph(xValues.size(), &xValues[0], &yValues_mean_energy_B2[0]);
    TGraph* graph_103 = new TGraph(xValues.size(), &xValues[0], &yValues_mean_energy_B3[0]);
    graph_103->SetTitle("Momento transverso vs Energia depositada promedio en B - Absorbedor 70 cm - Gaps - 3 Fibras Muones");
    graph_103->SetMarkerStyle(107);
    graph_103->SetMarkerColor(kViolet-6); 
    graph_103->SetMarkerSize(3);
    graph_103->GetXaxis()->SetTitle("Momento transverso [GeV/c]");
    graph_103->GetYaxis()->SetTitle("Energia depositada promedio [MeV]");
    graph_103->Draw("AP");

   graph_102->SetMarkerStyle(111);
   graph_102->SetMarkerColor(kRed+2); 
   graph_102->SetMarkerSize(3);
   graph_102->Draw("P SAME");

   graph_10->SetMarkerStyle(109);
   graph_10->SetMarkerColor(kAzure-3); 
   graph_10->SetMarkerSize(3);
   graph_10->Draw("P SAME");

      double xMax_det_B = graph_10->GetXaxis()->GetXmax();
    TLine *line_detmuB = new TLine(0, mean1B, xMax_det_B, mean1B);
    line_detmuB->SetLineColor(kAzure);
    line_detmuB->SetLineWidth(2);
    line_detmuB->SetLineStyle(1);
    line_detmuB->Draw("same");

        TLine *line_detmuB2 = new TLine(0, mean2B, xMax_det_B, mean2B);
    line_detmuB2->SetLineColor(kRed);
    line_detmuB2->SetLineWidth(2);
    line_detmuB2->SetLineStyle(1);
    line_detmuB2->Draw("same");

        TLine *line_detmuB3 = new TLine(0, mean3B, xMax_det_B, mean3B);
    line_detmuB3->SetLineColor(kViolet);
    line_detmuB3->SetLineWidth(2);
    line_detmuB3->SetLineStyle(1);
    line_detmuB3->Draw("same");

    // Añadir leyenda
    TLegend* legend_10 = new TLegend(0.7, 0.7, 0.9, 0.9);
    legend_10->AddEntry(graph_10, "Gap: 20 cm", "lp");
    legend_10->AddEntry(graph_102, "Gap: 10 cm", "lp");
    legend_10->AddEntry(graph_103, "Gap: 0 cm", "lp");
    legend_10->AddEntry((TObject*)0, "p_{T} del #mu [0.1 , 2.5] GeV/c", "");
    legend_10->Draw();

    canvas_10->SetGrid();
    canvas_10->Update();
    //canvas_10->SaveAs("figures_gap_mu_prime/promedio_edep_B_pt_20gap_muones.png");








//piones 
// HITS

TCanvas *canvas_hit_pi = new TCanvas("hits_pi", "Histogram hits per gap by pions", 1600, 1200);
canvas_hit_pi->cd();


//(1)
TH1D *graph_h1pi = new TH1D("hits_20_pi", "hits gap 20 by pi", 2, 0, 2);

graph_h1pi->SetLineColor(kMagenta+2);
graph_h1pi->SetFillColor(kMagenta-3);
graph_h1pi->SetFillStyle(3006);



    for (Long64_t i = 0; i < nEntries4; ++i) {
       tree4->GetEntry(i);
       graph_h1pi->Fill(Hit4);    
    }

graph_h1pi->SetTitle("Hits en ambas capas - Absorbedor 70 cm - los 3 gaps - 3 Fibras Piones");
graph_h1pi->GetXaxis()->SetTitle("Hits");
graph_h1pi->GetYaxis()->SetTitle("Entradas");
graph_h1pi->SetStats(0);

graph_h1pi->Draw("HIST");


//(2)
TH1D *graph_h2pi = new TH1D("hits_10_pi", "hits gap 10 by pi", 2, 0, 2);

graph_h2pi->SetLineColor(kCyan+3);
graph_h2pi->SetFillColor(kCyan-3);
graph_h2pi->SetFillStyle(3007);


    for (Long64_t i = 0; i < nEntries5; ++i) {
       tree5->GetEntry(i);
       graph_h2pi->Fill(Hit5);    
    }

graph_h2pi->Draw("HIST SAME");

//(3)
TH1D *graph_h3pi = new TH1D("hits_0_pi", "Total energy deposition gap 0 pi ", 2, 0, 2);

graph_h3pi->SetLineColor(kSpring+3);
graph_h3pi->SetFillColor(kSpring+3);
graph_h3pi->SetFillStyle(3004);


    for (Long64_t i = 0; i < nEntries6; ++i) {
       tree6->GetEntry(i);
       graph_h3pi->Fill(Hit6);    
    }

graph_h3pi->Draw("HIST SAME");

    double meanh1pi = graph_h1pi->GetMean();    
    double meanh2pi = graph_h2pi->GetMean();
    double meanh3pi = graph_h3pi->GetMean();


auto legend4pi = new TLegend(0.65, 0.7, 0.88, 0.88);
legend4pi->AddEntry((TObject*)0, "1 : Si hit, 0: No hit", "");
legend4pi->AddEntry(graph_h1pi, Form("Gap 20 cm | prom = %.2f hits", meanh1pi), "f");
legend4pi->AddEntry(graph_h2pi, Form("Gap 10 cm | prom = %.2f hits", meanh2pi), "f");
legend4pi->AddEntry(graph_h3pi, Form("Gap 0 cm | prom = %.2f hits", meanh3pi), "f");
legend4pi->AddEntry((TObject*)0, "p_{T} del #mu [0.1 , 2.5] GeV/c", "");

legend4pi->SetBorderSize(0);
legend4pi->SetFillStyle(0);
legend4pi->Draw();


canvas_hit_pi->SetGrid();
canvas_hit_pi->Update();







//(2) (Piones) Edep en ambas capas para gap 20 vs 10 vs 0
TCanvas *canvas_1p = new TCanvas("total_edep_pions", "Histogram edep both layers pions", 1600, 1200);
canvas_1p->cd();
canvas_1p->SetLogy();

//(I)
TH1D *graph_41p = new TH1D("Total_energy_20_pions", "Total energy gap 20 pions", 96, 0, 27);
graph_41p->SetLineColor(kMagenta+2);
graph_41p->SetFillColor(kMagenta-3);
graph_41p->SetFillStyle(3001);


for (Long64_t i = 0; i < nEntries4; ++i) {
    tree4->GetEntry(i);
    if ( total_energy_deposition4 > 0 ){
   graph_41p->Fill(total_energy_deposition4);  
    }   
}
graph_41p->SetTitle("Energia total depositada en el modulo - Absorbedor 70 cm - los 3 gaps - 3 Fibras Piones");
graph_41p->GetXaxis()->SetTitle("Energia [MeV]");
graph_41p->GetYaxis()->SetTitle("Entradas");
graph_41p->SetStats(0);

graph_41p->Draw("HIST");


//(II)
TH1D *graph_42p= new TH1D("Total_energy_10_pions", "Total energy gap 10 pions", 97, 0, 35);
graph_42p->SetLineColor(kCyan+3);
graph_42p->SetFillColor(kCyan-3);
graph_42p->SetFillStyle(3006);


for (Long64_t i = 0; i < nEntries5; ++i) {
    tree5->GetEntry(i);
    if (total_energy_deposition5 > 0 ){
   graph_42p->Fill(total_energy_deposition5);  
    }   
}

graph_42p->Draw("HIST SAME");

//(III)
TH1D *graph_43p= new TH1D("Total_energy_0_pions", "Total energy gap 0 pions", 96, 0, 33);
graph_43p->SetLineColor(kSpring+3);
graph_43p->SetFillColor(kSpring+9);
graph_43p->SetFillStyle(3007);


for (Long64_t i = 0; i < nEntries6; ++i) {
    tree6->GetEntry(i);
    if (total_energy_deposition6 > 0 ){
   graph_43p->Fill(total_energy_deposition6);  
    }   
}

graph_43p->Draw("HIST SAME");

    double mean1p = graph_41p->GetMean();
    double stddev1p = graph_41p->GetStdDev();
    Long64_t entries1p = graph_41p->GetEntries();

    double mean2p = graph_42p->GetMean();
    double stddev2p = graph_42p->GetStdDev();
    Long64_t entries2p = graph_42p->GetEntries();

    double mean3p = graph_43p->GetMean();
    double stddev3p = graph_43p->GetStdDev();
    Long64_t entries3p = graph_43p->GetEntries();

auto legendp = new TLegend(0.5, 0.7, 0.9, 0.9);
legendp->AddEntry(graph_41p, Form("Gap 20 cm | prom = %.2f MeV | #sigma =  %.2f | evts:  %lld ", mean1p,stddev1p,entries1p), "f");
legendp->AddEntry(graph_42p, Form("Gap 10 cm | prom = %.2f MeV | #sigma =  %.2f | evts:  %lld ", mean2p,stddev2p,entries2p), "f");
legendp->AddEntry(graph_43p, Form("Gap 0 cm | prom = %.2f MeV | #sigma =  %.2f | evts:  %lld ", mean3p,stddev3p,entries3p), "f");
legendp->AddEntry((TObject*)0, "p_{T} del #pi [0.1 , 2.5] GeV/c", "");
legendp->SetBorderSize(1);
legendp->SetFillStyle(1001);
legendp->SetFillColor(kWhite);
legendp->SetTextSize(0.02);    
legendp->SetTextFont(42); 
legendp->Draw();


canvas_1p->SetGrid();
canvas_1p->Update();





//Piones - B
TCanvas *canvas_piB = new TCanvas("Total_edep_pions_B", "Histogram edep layer B pions", 1600, 1200);
canvas_piB->cd();
canvas_piB->SetLogy();

//(I)
TH1D *graph_20piB = new TH1D("edep_20_pions_B", "energy gap 20 pions B", 96, 0, 18); 
graph_20piB->SetLineColor(kMagenta+2);
graph_20piB->SetFillColor(kMagenta-3);
graph_20piB->SetFillStyle(3001);


for (Long64_t i = 0; i < nEntries4; ++i) {
    tree4->GetEntry(i);
    if ( total_edep_layer_B4 > 0 ){
   graph_20piB->Fill(total_edep_layer_B4);  
    }   
}
graph_20piB->SetTitle("Energia depositada en capa B - Absorbedor 70 cm - los 3 gaps - 3 Fibras Piones");
graph_20piB->GetXaxis()->SetTitle("Energia [MeV]");
graph_20piB->GetYaxis()->SetTitle("Entradas");
graph_20piB->SetStats(0);

graph_20piB->Draw("HIST");


//(II)
TH1D *graph_10piB= new TH1D("edep_10_pions_B", "Edep photons gap 10 pions B", 97, 0, 10.5); 
graph_10piB->SetLineColor(kCyan+3);
graph_10piB->SetFillColor(kCyan-3);
graph_10piB->SetFillStyle(3006);


for (Long64_t i = 0; i < nEntries5; ++i) {
    tree5->GetEntry(i);
    if ( total_edep_layer_B5 > 0 ){
   graph_10piB->Fill(total_edep_layer_B5);  
    }   
}

graph_10piB->Draw("HIST SAME");

//(III)
TH1D *graph_0piB= new TH1D("edep_0_pions_B", "Edep gap 0 pions B", 96, 0, 11.5); 
graph_0piB->SetLineColor(kSpring+3);
graph_0piB->SetFillColor(kSpring+9);
graph_0piB->SetFillStyle(3007);


for (Long64_t i = 0; i < nEntries6; ++i) {
    tree6->GetEntry(i);
    if ( total_edep_layer_B6 > 0 ){
   graph_0piB->Fill(total_edep_layer_B6);  
    }   
}

graph_0piB->Draw("HIST SAME");

    double mean1piB = graph_20piB->GetMean();
    double stddev1piB = graph_20piB->GetStdDev();
    Long64_t entries1piB = graph_20piB->GetEntries();

    double mean2piB = graph_10piB->GetMean();
    double stddev2piB = graph_10piB->GetStdDev();
    Long64_t entries2piB = graph_10piB->GetEntries();

    double mean3piB = graph_0piB->GetMean();
    double stddev3piB = graph_0piB->GetStdDev();
    Long64_t entries3piB = graph_0piB->GetEntries();

auto legendpiB = new TLegend(0.5, 0.7, 0.9, 0.9);
legendpiB->AddEntry(graph_20piB, Form("Gap 20 cm | prom = %.2f MeV | #sigma =  %.2f | evts:  %lld ", mean1piB,stddev1piB,entries1piB), "f");
legendpiB->AddEntry(graph_10piB, Form("Gap 10 cm | prom = %.2f MeV | #sigma =  %.2f | evts:  %lld ", mean2piB,stddev2piB,entries2piB), "f");
legendpiB->AddEntry(graph_0piB, Form("Gap 0 cm | prom = %.2f MeV | #sigma =  %.2f | evts:  %lld ", mean3piB,stddev3piB,entries3piB), "f");
legendpiB->AddEntry((TObject*)0, "p_{T} del #pi [0.1 , 2.5] GeV/c", "");
legendpiB->SetBorderSize(1);
legendpiB->SetFillStyle(1001);
legendpiB->SetFillColor(kWhite);
legendpiB->SetTextSize(0.02);    
legendpiB->SetTextFont(42); 
legendpiB->Draw();


canvas_piB->SetGrid();
canvas_piB->Update();





// secundarias muones Edep

//(3) (muones secundarias) Fotones detectados por ambas capas TOTALES

TCanvas *canvas_secmu = new TCanvas("Edep_muons_sec", "Histogram Edep both layers _muons_sec", 1600, 1200);
canvas_secmu->cd();
canvas_secmu->SetLogy();

//(I)
TH1D *graph_20musec = new TH1D("Edep_20_muons_sec", "Edep gap 20 _muons_sec", 96, 0, 31); 
graph_20musec->SetLineColor(kRed+1);
graph_20musec->SetFillColor(kRed);
graph_20musec->SetFillStyle(3001);


for (Long64_t i = 0; i < nEntries; ++i) {
    tree->GetEntry(i);
    if ( total_edep_sec > 0 ){
   graph_20musec ->Fill(total_edep_sec);  
    }   
}
graph_20musec->SetTitle("(sec) Energia depositada por ambas capas  - Absorbedor 70 cm - los 3 gaps - 3 Fibras Muones - Secundarias");
graph_20musec->GetXaxis()->SetTitle("Energia [MeV]");
graph_20musec->GetYaxis()->SetTitle("Entradas");
graph_20musec->SetStats(0);

graph_20musec ->Draw("HIST");


//(II)
TH1D *graph_10musec = new TH1D("edep_10_sec_muons", "Edep gap 10 muons_sec", 97, 0, 25); 
graph_10musec->SetLineColor(kBlue+2);
graph_10musec->SetFillColor(kBlue-3);
graph_10musec->SetFillStyle(3006);


for (Long64_t i = 0; i < nEntries2; ++i) {
    tree2->GetEntry(i);
    if (total_edep_sec2 > 0 ){
   graph_10musec->Fill(total_edep_sec2);  
    }   
}

graph_10musec ->Draw("HIST SAME");

//(III)
TH1D *graph_0musec = new TH1D("Edep_0_muons_sec", "Edep gap 0 muons_sec", 96, 0,24);
graph_0musec->SetLineColor(kGreen+3);
graph_0musec->SetFillColor(kGreen-2);
graph_0musec->SetFillStyle(3007);


for (Long64_t i = 0; i < nEntries3; ++i) {
    tree3->GetEntry(i);
    if (total_edep_sec3 > 0 ){
   graph_0musec ->Fill(total_edep_sec3);  
    }   
}

graph_0musec ->Draw("HIST SAME");

    double mean1musec = graph_20musec ->GetMean();
    double stddev1musec = graph_20musec ->GetStdDev();
    Long64_t entries1musec = graph_20musec->GetEntries(); 

    double mean2musec = graph_10musec ->GetMean();
    double stddev2musec = graph_10musec ->GetStdDev();
    Long64_t entries2musec = graph_10musec->GetEntries(); 

    double mean3musec = graph_0musec ->GetMean();
    double stddev3musec = graph_0musec ->GetStdDev();
    Long64_t entries3musec = graph_0musec->GetEntries(); 

auto legendmusec = new TLegend(0.5, 0.7, 0.9, 0.9);
legendmusec->AddEntry(graph_20musec , Form("Gap 20 cm | prom = %.2f MeV | #sigma =  %.2f | evts:  %lld ", mean1musec,stddev1musec,entries1musec), "f");
legendmusec->AddEntry(graph_10musec , Form("Gap 10 cm | prom = %.2f MeV | #sigma =  %.2f | evts:  %lld ", mean2musec,stddev2musec,entries2musec), "f");
legendmusec->AddEntry(graph_0musec , Form("Gap 0 cm | prom = %.2f MeV | #sigma =  %.2f | evts:  %lld ", mean3musec,stddev3musec,entries3musec), "f");
legendmusec->AddEntry((TObject*)0, "p_{T} del #mu [0.1 , 2.5] GeV/c", "");
legendmusec->SetBorderSize(1);
legendmusec->SetFillStyle(1001);
legendmusec->SetFillColor(kWhite);
legendmusec->SetTextSize(0.02);    
legendmusec->SetTextFont(42); 
legendmusec->Draw();


canvas_secmu->SetGrid();
canvas_secmu->Update();






// Edep Muones - secundarias - B
TCanvas *canvas_secmuB = new TCanvas("Edep_muons_sec_B", "Histogram Edep both layers _muons_sec_B", 1600, 1200);
canvas_secmuB->cd();
canvas_secmuB->SetLogy();

//(I)
TH1D *graph_20musecB = new TH1D("Edep_20_muons_secB", "Edep gap 20 _muons_sec_B", 96, 0, 12); 
graph_20musecB ->SetLineColor(kRed+1);
graph_20musecB ->SetFillColor(kRed);
graph_20musecB ->SetFillStyle(3001);


for (Long64_t i = 0; i < nEntries; ++i) {
    tree->GetEntry(i);
    if ( edep_sec_B > 0 ){
   graph_20musecB ->Fill(edep_sec_B);  
    }   
}
graph_20musecB ->SetTitle("(sec) Energia depositada en capa B - Absorbedor 70 cm - los 3 gaps - 3 Fibras Muones - Secundarias");
graph_20musecB ->GetXaxis()->SetTitle("Energia [MeV]");
graph_20musecB ->GetYaxis()->SetTitle("Entradas");
graph_20musecB ->SetStats(0);

graph_20musecB ->Draw("HIST");


//(II)
TH1D *graph_10musecB = new TH1D("Edep_sec_10_muons_B", "Edep gap 10 muons_sec_B", 97, 0, 10); 
graph_10musecB ->SetLineColor(kBlue+2);
graph_10musecB ->SetFillColor(kBlue-3);
graph_10musecB ->SetFillStyle(3006);


for (Long64_t i = 0; i < nEntries2; ++i) {
    tree2->GetEntry(i);
    if (edep_sec_B2 > 0 ){
   graph_10musecB ->Fill(edep_sec_B2);  
    }   
}

graph_10musecB ->Draw("HIST SAME");

//(III)
TH1D *graph_0musecB = new TH1D("Edep_0_muons_sec_B", "Edep gap 0 muons_sec_B", 96, 0,13);
graph_0musecB ->SetLineColor(kGreen+3);
graph_0musecB ->SetFillColor(kGreen-2);
graph_0musecB ->SetFillStyle(3007);


for (Long64_t i = 0; i < nEntries3; ++i) {
    tree3->GetEntry(i);
    if (edep_sec_B3 > 0 ){
   graph_0musecB ->Fill(edep_sec_B3);  
    }   
}

graph_0musecB ->Draw("HIST SAME");

    double mean1musecB = graph_20musecB->GetMean();
    double stddev1musecB = graph_20musecB->GetStdDev();
    Long64_t entries1musecB = graph_20musecB->GetEntries(); 

    double mean2musecB = graph_10musecB->GetMean();
    double stddev2musecB = graph_10musecB->GetStdDev();
    Long64_t entries2musecB = graph_10musecB->GetEntries();

    double mean3musecB = graph_0musecB->GetMean();
    double stddev3musecB = graph_0musecB->GetStdDev();
    Long64_t entries3musecB = graph_0musecB->GetEntries();

auto legendmusecB = new TLegend(0.5, 0.7, 0.9, 0.9);
legendmusecB->AddEntry(graph_20musecB , Form("Gap 20 cm | prom = %.2f MeV | #sigma =  %.2f | evts:  %lld ", mean1musecB, stddev1musecB, entries1musecB), "f");
legendmusecB->AddEntry(graph_10musecB , Form("Gap 10 cm | prom = %.2f MeV | #sigma =  %.2f | evts:  %lld ", mean2musecB, stddev2musecB, entries2musecB), "f");
legendmusecB->AddEntry(graph_0musecB , Form("Gap 0 cm | prom = %.2f MeV | #sigma =  %.2f | evts:  %lld ", mean3musecB, stddev3musecB, entries3musecB), "f");
legendmusecB->AddEntry((TObject*)0, "p_{T} del #mu [0.1 , 2.5] GeV/c", "");
legendmusecB->SetBorderSize(1);
legendmusecB->SetFillStyle(1001);
legendmusecB->SetFillColor(kWhite);
legendmusecB->SetTextSize(0.02);    
legendmusecB->SetTextFont(42); 
legendmusecB->Draw();


canvas_secmuB->SetGrid();
canvas_secmuB->Update();










//(4.1) (Piones - secundarias - B) Fotones detectados en ambas capas para gap 20 vs 10 vs 0
TCanvas *canvas_secpiB = new TCanvas("Edep_pions_sec_B", "Edep layer B pions sec", 1600, 1200);
canvas_secpiB->cd();
canvas_secpiB->SetLogy();

//(I)
TH1D *graph_20secpiB = new TH1D("Edep_20_pions_sec_B", "Edep gap 20 pions sec B", 96, 0,86 ); 
graph_20secpiB->SetLineColor(kMagenta+2);
graph_20secpiB->SetFillColor(kMagenta-3);
graph_20secpiB->SetFillStyle(3001);


for (Long64_t i = 0; i < nEntries4; ++i) {
    tree4->GetEntry(i);
    if ( edep_sec_B4 > 0 ){
   graph_20secpiB->Fill(edep_sec_B4);  
    }   
}
graph_20secpiB->SetTitle("(sec) Energia depositada capa B - Absorbedor 70 cm - los 3 gaps - 3 Fibras Piones - secundarias");
graph_20secpiB->GetXaxis()->SetTitle("Fotones");
graph_20secpiB->GetYaxis()->SetTitle("Entradas");
graph_20secpiB->SetStats(0);

graph_20secpiB->Draw("HIST");


//(II)
TH1D *graph_10secpiB= new TH1D("Edep_10_pions_sec_B", "Edep gap 10 pions sec B", 97, 0, 42); 
graph_10secpiB->SetLineColor(kCyan+3);
graph_10secpiB->SetFillColor(kCyan-3);
graph_10secpiB->SetFillStyle(3006);


for (Long64_t i = 0; i < nEntries5; ++i) {
    tree5->GetEntry(i);
    if (edep_sec_B5 > 0 ){
   graph_10secpiB->Fill(edep_sec_B5);  
    }   
}

graph_10secpiB->Draw("HIST SAME");

//(III)
TH1D *graph_0secpiB= new TH1D("Edep_0_pions_sec_B", "Edep gap 0 pions_sec B", 96, 0, 52); 
graph_0secpiB->SetLineColor(kSpring+3);
graph_0secpiB->SetFillColor(kSpring+9);
graph_0secpiB->SetFillStyle(3007);


for (Long64_t i = 0; i < nEntries6; ++i) {
    tree6->GetEntry(i);
    if (edep_sec_B6 > 0 ){
   graph_0secpiB->Fill(edep_sec_B6);  
    }   
}

graph_0secpiB->Draw("HIST SAME");

    double mean1psecB = graph_20secpiB->GetMean();
    double stddev1psecB = graph_20secpiB->GetStdDev();
    Long64_t entries1psecB = graph_20secpiB->GetEntries(); 

    double mean2psecB = graph_10secpiB->GetMean();
    double stddev2psecB = graph_10secpiB->GetStdDev();
    Long64_t entries2psecB = graph_10secpiB->GetEntries();

    double mean3psecB = graph_0secpiB->GetMean();
    double stddev3psecB = graph_0secpiB->GetStdDev();
    Long64_t entries3psecB = graph_0secpiB->GetEntries();

auto legendpsecB = new TLegend(0.5, 0.7, 0.9, 0.9);
legendpsecB->AddEntry(graph_20secpiB, Form("Gap 20 cm | prom = %.2f MeV | #sigma =  %.2f | evts:  %lld ", mean1psecB,stddev1psecB,entries1psecB), "f");
legendpsecB->AddEntry(graph_10secpiB, Form("Gap 10 cm | prom = %.2f MeV | #sigma =  %.2f | evts:  %lld ", mean2psecB,stddev2psecB,entries2psecB), "f");
legendpsecB->AddEntry(graph_0secpiB, Form("Gap 0 cm | prom = %.2f MeV | #sigma =  %.2f | evts:  %lld ", mean3psecB,stddev3psecB,entries3psecB), "f");
legendpsecB->AddEntry((TObject*)0, "p_{T} del #pi [0.1 , 2.5] GeV/c", "");
legendpsecB->SetBorderSize(1);
legendpsecB->SetFillStyle(1001);
legendpsecB->SetFillColor(kWhite);
legendpsecB->SetTextSize(0.02);    
legendpsecB->SetTextFont(42); 
legendpsecB->Draw();


canvas_secpiB->SetGrid();
canvas_secpiB->Update();



//Promedio edep B piones
vector<int> HitCounts4(20, 0);
vector<Double_t> edep_B4(20, 0);
                
vector<int> HitCounts5(20, 0);
vector<Double_t> edep_B5(20, 0);
              
vector<int> HitCounts6(20, 0);
vector<Double_t> edep_B6(20, 0);

std::vector<double> momentumEdges2 = { 0.10, 0.22, 0.34, 0.46, 
    0.58, 0.7, 0.82, 0.94, 1.06, 1.18, 1.30, 1.42, 1.54, 1.66, 
    1.78, 1.9, 2.02, 2.14, 2.26, 2.38, 2.50};


for (Long64_t i = 0; i < nEntries4; ++i) {
    tree4->GetEntry(i);
    int momentumRange = -1;

     for (int j = 0; j < 20; ++j) {
        if (p_t4 >= momentumEdges2[j] && p_t4 < momentumEdges2[j+1]) {
            momentumRange = j;
            break;
            }}

        edep_B4[momentumRange] += total_edep_layer_B4;

    if(Hit4 == 1){
        HitCounts4[momentumRange]++;
    }
}

for (Long64_t i = 0; i < nEntries5; ++i) {
    tree5->GetEntry(i);
    int momentumRange = -1;

     for (int j = 0; j < 20; ++j) {
        if (p_t5 >= momentumEdges2[j] && p_t5 < momentumEdges2[j+1]) {
            momentumRange = j;
            break;
            }}

            edep_B5[momentumRange] += total_edep_layer_B5;
    if(Hit5 == 1){
        HitCounts5[momentumRange]++;
    }
}

for (Long64_t i = 0; i < nEntries6; ++i) {
    tree6->GetEntry(i);
    int momentumRange = -1;

     for (int j = 0; j < 20; ++j) {
        if (p_t6 >= momentumEdges2[j] && p_t6 < momentumEdges2[j+1]) {
            momentumRange = j;
            break;
            }}

            edep_B6[momentumRange] += total_edep_layer_B6;
    if(Hit6 == 1){
        HitCounts6[momentumRange]++;
    }
}

      


vector<Double_t> yValues_mean_energy_B4;
for (int i = 0; i < 20; ++i) {
       double avgEnergy_B4 = (HitCounts4[i] > 0) ? edep_B4[i] / HitCounts4[i] : 0.0;
       yValues_mean_energy_B4.push_back(avgEnergy_B4);
    }

vector<Double_t> yValues_mean_energy_B5;
for (int i = 0; i < 20; ++i) {
        double avgEnergy_B5 = (HitCounts5[i] > 0) ? edep_B5[i] / HitCounts5[i] : 0.0;
       yValues_mean_energy_B5.push_back(avgEnergy_B5);
    }
vector<Double_t> yValues_mean_energy_B6;
for (int i = 0; i < 20; ++i) {
        double avgEnergy_B6 = (HitCounts6[i] > 0) ? edep_B6[i] / HitCounts6[i] : 0.0;
        yValues_mean_energy_B6.push_back(avgEnergy_B6);
    }



    
TCanvas* canvas_10p = new TCanvas("average_edep_B_pi", "Average Edep vs Transverse Momentum for pions with absorber  in Layer B", 1600, 1200);
    TGraph* graph_10p = new TGraph(xValues.size(), &xValues[0], &yValues_mean_energy_B4[0]);
    TGraph* graph_102p = new TGraph(xValues.size(), &xValues[0], &yValues_mean_energy_B5[0]);
    TGraph* graph_103p = new TGraph(xValues.size(), &xValues[0], &yValues_mean_energy_B6[0]);
    graph_10p->SetTitle("Momento transverso vs energia depositada promedio en B - Absorbedor 70 cm - Gaps - 3 Fibras Piones");
    graph_10p->SetMarkerStyle(109);
    graph_10p->SetMarkerColor(kMagenta+2); 
    graph_10p->SetMarkerSize(3);
    graph_10p->GetXaxis()->SetTitle("Momento transverso [GeV/c]");
    graph_10p->GetYaxis()->SetTitle("Energia depositada promedio [MeV]");
    graph_10p->Draw("AP");

   graph_102p->SetMarkerStyle(111);
   graph_102p->SetMarkerColor(kCyan+2); 
   graph_102p->SetMarkerSize(3);
   graph_102p->Draw("P SAME");

   graph_103p->SetMarkerStyle(107);
    graph_103p->SetMarkerColor(kSpring-6); 
    graph_103p->SetMarkerSize(3);
    graph_103p->Draw("P SAME");


   double xMax_det_Bp = graph_10p->GetXaxis()->GetXmax();
    TLine *line_detmuBp = new TLine(0, mean1piB, xMax_det_Bp, mean1piB);
    line_detmuBp->SetLineColor(kMagenta+2);
    line_detmuBp->SetLineWidth(2);
    line_detmuBp->SetLineStyle(1);
    line_detmuBp->Draw("same");

        TLine *line_detmuB2p = new TLine(0, mean2piB, xMax_det_Bp, mean2piB);
    line_detmuB2p->SetLineColor(kCyan+2);
    line_detmuB2p->SetLineWidth(2);
    line_detmuB2p->SetLineStyle(1);
    line_detmuB2p->Draw("same");

        TLine *line_detmuB3p = new TLine(0, mean3piB, xMax_det_Bp, mean3piB);
    line_detmuB3p->SetLineColor(kSpring-6);
    line_detmuB3p->SetLineWidth(2);
    line_detmuB3p->SetLineStyle(1);
    line_detmuB3p->Draw("same");

    // Añadir leyenda
    TLegend* legend_10p = new TLegend(0.7, 0.7, 0.9, 0.9);
    legend_10p->AddEntry(graph_10p, "Gap: 20 cm", "lp");
    legend_10p->AddEntry(graph_102p, "Gap: 10 cm", "lp");
    legend_10p->AddEntry(graph_103p, "Gap: 0 cm", "lp");
    legend_10p->AddEntry((TObject*)0, "p_{T} del #pi [0.1 , 2.5] GeV/c", "");
    legend_10p->Draw();

    canvas_10p->SetGrid();
    canvas_10p->Update();



}
