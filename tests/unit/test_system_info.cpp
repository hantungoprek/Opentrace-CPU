#include <cassert>
#include <iostream>
#include "core/system/system_info.hpp"

using namespace cpu_benchmark::core::system;

void test_os_info() {
    std::cout << "[Test] Running test_os_info..." << std::endl;
    auto os = OSInfoProvider::get_os_info();
    assert(!os.name.empty());
    assert(os.name != "Unknown OS");
    assert(!os.architecture.empty());
    std::cout << "  Passed: OS=" << os.name << " " << os.version << " (" << os.architecture << ")" << std::endl;
}

void test_cpu_info() {
    std::cout << "[Test] Running test_cpu_info..." << std::endl;
    auto cpu = CPUInfoProvider::get_cpu_info();
    assert(cpu.logical_processors >= 1);
    assert(!cpu.architecture.empty());
    assert(!cpu.model_name.empty());
    std::cout << "  Passed: CPU=" << cpu.model_name << ", logical=" << cpu.logical_processors 
              << ", physical=" << cpu.physical_cores << std::endl;
}

void test_memory_info() {
    std::cout << "[Test] Running test_memory_info..." << std::endl;
    auto mem = MemoryInfoProvider::get_memory_info();
    assert(!mem.total_formatted.empty());
    assert(mem.total_bytes > 0);
    std::cout << "  Passed: Total RAM=" << mem.total_formatted << " (" << mem.total_bytes << " bytes)" << std::endl;
}

void test_cpu_features() {
    std::cout << "[Test] Running test_cpu_features..." << std::endl;
    auto features = CPUFeaturesProvider::detect_features();
    std::string feat_str = features.to_string();
    assert(!feat_str.empty());
    std::cout << "  Passed: Features=" << feat_str << std::endl;
}

int main() {
    std::cout << "=== Unit Tests: System Information (Phase 0) ===" << std::endl;
    test_os_info();
    test_cpu_info();
    test_memory_info();
    test_cpu_features();
    std::cout << "All System Information tests PASSED." << std::endl;
    return 0;
}
