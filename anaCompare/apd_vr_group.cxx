#include <iostream>
#include <vector>
#include <map>
#include <algorithm>
#include <cmath>
#include "TFile.h"
#include "TTree.h"
#include "TH1D.h"
#include "TString.h"

double calculate_mean(const std::vector<float>& data) {
    if (data.empty()) return 0.0;
    double sum = 0.0;
    for (float value : data) {
        sum += value;
    }
    return sum / data.size();
}

double calculate_variance(const std::vector<float>& data) {
    if (data.size() <= 1) return 0.0;
    
    double mean = calculate_mean(data);
    double sum_sq_diff = 0.0;
    
    for (float value : data) {
        double diff = value - mean;
        sum_sq_diff += diff * diff;
    }
    
    return sum_sq_diff / (data.size() - 1); // 样本方差（使用n-1）
}

double calculate_stddev(const std::vector<float>& data) {
    return std::sqrt(calculate_variance(data));
}


void apd_vr_group() {

    std::string input_file = "../data/factory/apd_8664_factory.root";
    std::string tree_name = "apdTree";
    
    std::string output_file = "../result/apd_vr_group.root";
    
    std::vector<int> excluded_apds = {6941, 6956, 6961, 6966, 6972};
    
    TFile* file_in = TFile::Open(input_file.c_str(), "READ");
    if (!file_in || file_in->IsZombie()) {
        std::cerr << "错误：无法打开输入文件 " << input_file << std::endl;
        return;
    }
    
    TTree* tree = (TTree*)file_in->Get(tree_name.c_str());
    if (!tree) {
        std::cerr << "错误：无法找到树 " << tree_name << std::endl;
        file_in->Close();
        return;
    }
    
    int APDNo;
    float Vr;
    tree->SetBranchAddress("APDNo", &APDNo);
    tree->SetBranchAddress("Vr", &Vr);
    
    std::vector<std::pair<int, float>> valid_events; // <APDNo, Vr>
    
    Long64_t nentries = tree->GetEntries();
    std::cout << "总事例数: " << nentries << std::endl;
    
    for (Long64_t i = 0; i < nentries; i++) {
        tree->GetEntry(i);
        
        if (std::find(excluded_apds.begin(), excluded_apds.end(), APDNo) == excluded_apds.end()) {
            valid_events.push_back(std::make_pair(APDNo, Vr));
        }
    }
    
    std::cout << "有效事例数（排除后）: " << valid_events.size() << std::endl;
    
    std::sort(valid_events.begin(), valid_events.end(), 
              [](const std::pair<int, float>& a, const std::pair<int, float>& b) {
                  return a.second < b.second;
              });
    
    int total_valid = valid_events.size();
    int group1_size = 32;
    int group2_size = 32;
    int group3_size = total_valid - group1_size - group2_size;
    
    if (group3_size < 0) {
        std::cerr << "错误：有效事例数不足以分成三组" << std::endl;
        file_in->Close();
        return;
    }
    
    std::cout << "分组情况: " << group1_size << " + " << group2_size << " + " << group3_size << " = " << total_valid << std::endl;
    
    std::vector<int> apd_group1, apd_group2, apd_group3;
    std::vector<float> vr_group1, vr_group2, vr_group3;
    
    for (int i = 0; i < total_valid; i++) {
        if (i < group1_size) {
            apd_group1.push_back(valid_events[i].first);
            vr_group1.push_back(valid_events[i].second);
        } else if (i < group1_size + group2_size) {
            apd_group2.push_back(valid_events[i].first);
            vr_group2.push_back(valid_events[i].second);
        } else {
            apd_group3.push_back(valid_events[i].first);
            vr_group3.push_back(valid_events[i].second);
        }
    }
 
    double mean1 = calculate_mean(vr_group1);
    double variance1 = calculate_variance(vr_group1);
    double stddev1 = calculate_stddev(vr_group1);
    
    double mean2 = calculate_mean(vr_group2);
    double variance2 = calculate_variance(vr_group2);
    double stddev2 = calculate_stddev(vr_group2);
    
    double mean3 = calculate_mean(vr_group3);
    double variance3 = calculate_variance(vr_group3);
    double stddev3 = calculate_stddev(vr_group3);
   
    std::cout << "\n=== 分组结果 ===" << std::endl;
    std::cout << "第一组 (" << apd_group1.size() << " 个事例): ";
	std::cout << "第一组方差：" << variance1 <<endl;

    for (size_t i = 0; i < apd_group1.size(); i++) {
        std::cout << apd_group1[i];
        if (i < apd_group1.size() - 1) std::cout << ", ";
        if ((i + 1) % 10 == 0) std::cout << std::endl << "                 ";
    }
    std::cout << std::endl;
    
    std::cout << "第二组 (" << apd_group2.size() << " 个事例): ";
	std::cout << "第二组方差：" << variance2 <<endl;
    for (size_t i = 0; i < apd_group2.size(); i++) {
        std::cout << apd_group2[i];
        if (i < apd_group2.size() - 1) std::cout << ", ";
        if ((i + 1) % 10 == 0) std::cout << std::endl << "                 ";
    }
    std::cout << std::endl;
    
    std::cout << "第三组 (" << apd_group3.size() << " 个事例): ";
	std::cout << "第三组方差：" << variance3 <<endl;
    for (size_t i = 0; i < apd_group3.size(); i++) {
        std::cout << apd_group3[i];
        if (i < apd_group3.size() - 1) std::cout << ", ";
        if ((i + 1) % 10 == 0) std::cout << std::endl << "                 ";
    }
    std::cout << std::endl;
    
    TFile* file_out = TFile::Open(output_file.c_str(), "RECREATE");
    if (!file_out || file_out->IsZombie()) {
        std::cerr << "错误：无法创建输出文件 " << output_file << std::endl;
        file_in->Close();
        return;
    }
    
    float min_vr = valid_events.front().second;
    float max_vr = valid_events.back().second;
    int n_bins = 30; // 可以根据需要调整
    
    TH1D* hist_group1 = new TH1D("hist_group1", "group1 Vr;Vr;counts", 
                                n_bins, min_vr, max_vr);
    TH1D* hist_group2 = new TH1D("hist_group2", "group2 Vr;Vr;counts", 
                                n_bins, min_vr, max_vr);
    TH1D* hist_group3 = new TH1D("hist_group3", "group3 Vr;Vr;counts", 
                                n_bins, min_vr, max_vr);
    
    hist_group1->SetLineColor(kRed);
    hist_group1->SetFillColor(kRed);
    hist_group1->SetFillStyle(3003);
    
    hist_group2->SetLineColor(kBlue);
    hist_group2->SetFillColor(kBlue);
    hist_group2->SetFillStyle(3004);
    
    hist_group3->SetLineColor(kGreen);
    hist_group3->SetFillColor(kGreen);
    hist_group3->SetFillStyle(3005);
    
    for (float vr : vr_group1) {
        hist_group1->Fill(vr);
    }
    for (float vr : vr_group2) {
        hist_group2->Fill(vr);
    }
    for (float vr : vr_group3) {
        hist_group3->Fill(vr);
    }
    
    hist_group1->Write();
    hist_group2->Write();
    hist_group3->Write();
    
    TTree* tree_groups = new TTree("apd_groups", "APD分组数据");
    
    int group_id;
    int apd_no;
    float vr_value;
    
    tree_groups->Branch("GroupID", &group_id, "GroupID/I");
    tree_groups->Branch("APDNo", &apd_no, "APDNo/I");
    tree_groups->Branch("Vr", &vr_value, "Vr/F");
    
    group_id = 1;
    for (size_t i = 0; i < apd_group1.size(); i++) {
        apd_no = apd_group1[i];
        vr_value = vr_group1[i];
        tree_groups->Fill();
    }
    
    group_id = 2;
    for (size_t i = 0; i < apd_group2.size(); i++) {
        apd_no = apd_group2[i];
        vr_value = vr_group2[i];
        tree_groups->Fill();
    }
    
    group_id = 3;
    for (size_t i = 0; i < apd_group3.size(); i++) {
        apd_no = apd_group3[i];
        vr_value = vr_group3[i];
        tree_groups->Fill();
    }
    
    tree_groups->Write();
    
    std::cout << "\n=== 分组统计 ===" << std::endl;
    std::cout << "第一组: " << hist_group1->GetEntries() << " 个事例, Vr范围: " 
              << *std::min_element(vr_group1.begin(), vr_group1.end()) << " - "
              << *std::max_element(vr_group1.begin(), vr_group1.end()) << std::endl;
    std::cout << "第二组: " << hist_group2->GetEntries() << " 个事例, Vr范围: " 
              << *std::min_element(vr_group2.begin(), vr_group2.end()) << " - "
              << *std::max_element(vr_group2.begin(), vr_group2.end()) << std::endl;
    std::cout << "第三组: " << hist_group3->GetEntries() << " 个事例, Vr范围: " 
              << *std::min_element(vr_group3.begin(), vr_group3.end()) << " - "
              << *std::max_element(vr_group3.begin(), vr_group3.end()) << std::endl;
    
    file_out->Close();
    file_in->Close();
    
    std::cout << "\n处理完成！结果已保存到: " << output_file << std::endl;
    std::cout << "包含:" << std::endl;
    std::cout << "  - 三个Vr分布直方图: hist_group1, hist_group2, hist_group3" << std::endl;
    std::cout << "  - 分组数据树: apd_groups" << std::endl;
}

int main() {
    apd_vr_group();
    return 0;
}
