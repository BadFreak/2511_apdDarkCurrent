#include <iostream>
#include <map>
#include <vector>
#include "TTree.h"
#include "TFile.h"
#include "TH1D.h"

void compare() {
    // 打开两个ROOT文件
    TFile *factoryFile = new TFile("../data/factory/apd_8664_factory.root", "READ");
    TFile *testFile = new TFile("../data/204test/apd_8664_204test.root", "READ");
    
    if (!factoryFile || factoryFile->IsZombie()) {
        std::cerr << "错误：无法打开工厂测试文件" << std::endl;
        return;
    }
    
    if (!testFile || testFile->IsZombie()) {
        std::cerr << "错误：无法打开204测试文件" << std::endl;
        return;
    }
    
    // 获取树
    TTree *apdTree = (TTree*)factoryFile->Get("apdTree");
    TTree *processedTree = (TTree*)testFile->Get("ProcessedTree");
    
    if (!apdTree || !processedTree) {
        std::cerr << "Error:无法找到apdTree或ProcessedTree" << std::endl;
        factoryFile->Close();
        testFile->Close();
        return;
    }
    
    // 设置工厂测试树的分支地址
    Int_t factoryAPDNo;
    Float_t Vb, Vr, factoryId;
    apdTree->SetBranchAddress("APDNo", &factoryAPDNo);
    apdTree->SetBranchAddress("Vb", &Vb);
    apdTree->SetBranchAddress("Vr", &Vr);
    apdTree->SetBranchAddress("Id", &factoryId);
    
    // 创建映射表：APDNo -> (Vb, Vr, Id)
    std::map<Int_t, std::tuple<Float_t, Float_t, Float_t>> factoryMap;
    Long64_t nFactoryEntries = apdTree->GetEntries();
    
    std::cout << "读取工厂测试数据，共 " << nFactoryEntries << " 条记录..." << std::endl;
    for (Long64_t i = 0; i < nFactoryEntries; i++) {
        apdTree->GetEntry(i);
        factoryMap[factoryAPDNo] = std::make_tuple(Vb, Vr, factoryId);
    }
    
    // 设置处理后树的分支地址
    Int_t processedAPDNo;
    Double_t processedId;
    processedTree->SetBranchAddress("APDNo", &processedAPDNo);
    processedTree->SetBranchAddress("ProcessedId", &processedId);
    
    // 创建histogram来存储电流差值
    TH1D *hIdDiff = new TH1D("hIdDiff", "电流差值分布 (ProcessedId - FactoryId);差值 (nA);计数", 
                             100, -50, 50);
    
    // 记录在204test存在但factory不存在的APDNo
    std::vector<Int_t> notInFactory;
    std::vector<Double_t> notInFactoryIds;
    
    // 遍历处理后树，查找匹配的工厂测试数据并计算差值
    Long64_t nProcessedEntries = processedTree->GetEntries();
    std::cout << "\n处理后的测试数据，共 " << nProcessedEntries << " 条记录" << std::endl;
    std::cout << "\n匹配结果：" << std::endl;
    std::cout << "==========================================" << std::endl;
    std::cout << "APDNo\tProcessedId\tFactoryId\t差值\t匹配状态" << std::endl;
    std::cout << "==========================================" << std::endl;
    
    Int_t matchedCount = 0;
    Int_t notMatchedCount = 0;
    
    for (Long64_t i = 0; i < nProcessedEntries; i++) {
        processedTree->GetEntry(i);
        
        auto it = factoryMap.find(processedAPDNo);
        if (it != factoryMap.end()) {
            // 找到匹配，计算差值
            Float_t fid = std::get<2>(it->second);
            Double_t diff = processedId - fid;
            
            // 填充histogram
            hIdDiff->Fill(diff);
            
            std::cout << processedAPDNo << "\t" 
                      << processedId << "\t\t" 
                      << fid << "\t\t" 
                      << diff << "\t" 
                      << "匹配" << std::endl;
            matchedCount++;
        } else {
            // 未找到匹配，记录到列表
            notInFactory.push_back(processedAPDNo);
            notInFactoryIds.push_back(processedId);
            
            std::cout << processedAPDNo << "\t" 
                      << processedId << "\t\t" 
                      << "N/A" << "\t\t" 
                      << "N/A" << "\t" 
                      << "未匹配" << std::endl;
            notMatchedCount++;
        }
    }
    
    std::cout << "==========================================" << std::endl;
    std::cout << "\n统计信息：" << std::endl;
    std::cout << "匹配成功: " << matchedCount << " 条" << std::endl;
    std::cout << "未匹配: " << notMatchedCount << " 条" << std::endl;
    std::cout << "总记录数: " << nProcessedEntries << " 条" << std::endl;
    
    // 输出在204test存在但factory不存在的APDNo
    if (notInFactory.size() > 0) {
        std::cout << "\n在204test存在但factory不存在的APDNo：" << std::endl;
        std::cout << "==========================================" << std::endl;
        std::cout << "APDNo\tProcessedId" << std::endl;
        std::cout << "==========================================" << std::endl;
        for (size_t i = 0; i < notInFactory.size(); i++) {
            std::cout << notInFactory[i] << "\t" << notInFactoryIds[i] << std::endl;
        }
        std::cout << "==========================================" << std::endl;
    }
    
    // 输出histogram统计信息
    std::cout << "\n电流差值Histogram统计：" << std::endl;
    std::cout << "均值: " << hIdDiff->GetMean() << " nA" << std::endl;
    std::cout << "标准差: " << hIdDiff->GetStdDev() << " nA" << std::endl;
    std::cout << "条目数: " << hIdDiff->GetEntries() << std::endl;
    
    // 保存histogram到文件
    TFile *outputFile = new TFile("../result/compare_result.root", "RECREATE");
    hIdDiff->Write();
    
    // 创建并保存未匹配列表的树
    if (notInFactory.size() > 0) {
        TTree *notMatchedTree = new TTree("NotInFactory", "APDNo in 204test but not in factory");
        Int_t apdNo;
        Double_t procId;
        notMatchedTree->Branch("APDNo", &apdNo, "APDNo/I");
        notMatchedTree->Branch("ProcessedId", &procId, "ProcessedId/D");
        
        for (size_t i = 0; i < notInFactory.size(); i++) {
            apdNo = notInFactory[i];
            procId = notInFactoryIds[i];
            notMatchedTree->Fill();
        }
        notMatchedTree->Write();
    }
    
    outputFile->Close();
    delete outputFile;
    
    std::cout << "\n结果已保存到 compare_result.root 文件" << std::endl;
    
    // 关闭文件
    factoryFile->Close();
    testFile->Close();
    
    delete factoryFile;
    delete testFile;
}

