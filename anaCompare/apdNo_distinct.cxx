#include <iostream>
#include <vector>
#include <set>
#include <string>
#include "TFile.h"
#include "TTree.h"
#include "TBranch.h"

void apdNo_distinct() {
    std::string file1_path = "../data/factory/apd_8664_factory.root";
    std::string file2_path = "../data/204test/apd_8664_204test.root";
    
    std::string tree1_name = "apdTree";
    std::string tree2_name = "ProcessedTree";
    std::string branch_name = "APDNo";
    
    TFile* file1 = TFile::Open(file1_path.c_str());
    if (!file1 || file1->IsZombie()) {
        std::cerr << "错误：无法打开文件 " << file1_path << std::endl;
        return;
    }
    
    TTree* tree1 = (TTree*)file1->Get(tree1_name.c_str());
    if (!tree1) {
        std::cerr << "错误：无法找到树 " << tree1_name << " 在文件 " << file1_path << std::endl;
        file1->Close();
        return;
    }
    
    TFile* file2 = TFile::Open(file2_path.c_str());
    if (!file2 || file2->IsZombie()) {
        std::cerr << "错误：无法打开文件 " << file2_path << std::endl;
        file1->Close();
        return;
    }
    
    TTree* tree2 = (TTree*)file2->Get(tree2_name.c_str());
    if (!tree2) {
        std::cerr << "错误：无法找到树 " << tree2_name << " 在文件 " << file2_path << std::endl;
        file1->Close();
        file2->Close();
        return;
    }
    
    std::vector<int> apd_nos1;
    int apd_no1;
    tree1->SetBranchAddress(branch_name.c_str(), &apd_no1);
    
    Long64_t nentries1 = tree1->GetEntries();
    for (Long64_t i = 0; i < nentries1; i++) {
        tree1->GetEntry(i);
        apd_nos1.push_back(apd_no1);
    }
    
    std::vector<int> apd_nos2;
    int apd_no2;
    tree2->SetBranchAddress(branch_name.c_str(), &apd_no2);
    
    Long64_t nentries2 = tree2->GetEntries();
    for (Long64_t i = 0; i < nentries2; i++) {
        tree2->GetEntry(i);
        apd_nos2.push_back(apd_no2);
    }
    
    std::set<int> set1(apd_nos1.begin(), apd_nos1.end());
    std::set<int> set2(apd_nos2.begin(), apd_nos2.end());
    
    std::vector<int> only_in_file1;
    std::vector<int> only_in_file2;
    std::vector<int> common_values;
    
    for (int value : set1) {
        if (set2.find(value) == set2.end()) {
            only_in_file1.push_back(value);
        } else {
            common_values.push_back(value);
        }
    }
    
    for (int value : set2) {
        if (set1.find(value) == set1.end()) {
            only_in_file2.push_back(value);
        }
    }
    
    std::cout << "=== APDNo分支比较结果 ===" << std::endl;
    std::cout << "文件1: " << file1_path << " (树: " << tree1_name << ")" << std::endl;
    std::cout << "文件2: " << file2_path << " (树: " << tree2_name << ")" << std::endl;
    std::cout << "分支名: " << branch_name << std::endl;
    std::cout << std::endl;
    
    std::cout << "统计信息:" << std::endl;
    std::cout << "文件1条目数: " << nentries1 << std::endl;
    std::cout << "文件2条目数: " << nentries2 << std::endl;
    std::cout << "文件1唯一值数量: " << set1.size() << std::endl;
    std::cout << "文件2唯一值数量: " << set2.size() << std::endl;
    std::cout << "共同值数量: " << common_values.size() << std::endl;
    std::cout << "只在文件1中的值数量: " << only_in_file1.size() << std::endl;
    std::cout << "只在文件2中的值数量: " << only_in_file2.size() << std::endl;
    std::cout << std::endl;
    
    if (!only_in_file1.empty()) {
        std::cout << "只在文件1中的APDNo值 (" << only_in_file1.size() << " 个):" << std::endl;
        for (size_t i = 0; i < only_in_file1.size(); i++) {
            std::cout << only_in_file1[i];
            if (i < only_in_file1.size() - 1) std::cout << ", ";
            if ((i + 1) % 10 == 0) std::cout << std::endl; // 每10个值换行
        }
        std::cout << std::endl << std::endl;
    } else {
        std::cout << "没有只在文件1中的APDNo值" << std::endl << std::endl;
    }
    
    if (!only_in_file2.empty()) {
        std::cout << "只在文件2中的APDNo值 (" << only_in_file2.size() << " 个):" << std::endl;
        for (size_t i = 0; i < only_in_file2.size(); i++) {
            std::cout << only_in_file2[i];
            if (i < only_in_file2.size() - 1) std::cout << ", ";
            if ((i + 1) % 10 == 0) std::cout << std::endl; // 每10个值换行
        }
        std::cout << std::endl << std::endl;
    } else {
        std::cout << "没有只在文件2中的APDNo值" << std::endl << std::endl;
    }
    
    if (!common_values.empty() && common_values.size() <= 100) {
        std::cout << "共同APDNo值 (" << common_values.size() << " 个):" << std::endl;
        for (size_t i = 0; i < common_values.size(); i++) {
            std::cout << common_values[i];
            if (i < common_values.size() - 1) std::cout << ", ";
            if ((i + 1) % 10 == 0) std::cout << std::endl;
        }
        std::cout << std::endl;
    } else if (common_values.size() > 50) {
        std::cout << "共同APDNo值 (" << common_values.size() << " 个，显示前50个):" << std::endl;
        for (size_t i = 0; i < 50 && i < common_values.size(); i++) {
            std::cout << common_values[i];
            if (i < 49 && i < common_values.size() - 1) std::cout << ", ";
            if ((i + 1) % 10 == 0) std::cout << std::endl;
        }
        std::cout << "..." << std::endl << std::endl;
    }
    
    file1->Close();
    file2->Close();
    delete file1;
    delete file2;
    
    std::cout << "比较完成！" << std::endl;
}

int main() {
    apdNo_distinct();
    return 0;
}
