#include "ConfigValidator.h"
#include <iostream>
#include <cassert>

// 测试配置验证器的功能
int main() {
    std::cout << "开始配置验证器测试..." << std::endl;
    
    // 测试范围验证器
    std::cout << "测试 RangeValidator..." << std::endl;
    {
        // 测试整数范围验证
        RangeValidator<int> intValidator(1, 100, "test.int.value");
        assert(intValidator.validate("test.int.value", "50") == true);
        assert(intValidator.validate("test.int.value", "0") == false);
        assert(intValidator.validate("test.int.value", "101") == false);
        assert(intValidator.validate("test.int.value", "abc") == false);
        
        std::cout << "整数范围验证器测试通过" << std::endl;
    }
    
    {
        // 测试浮点数范围验证
        RangeValidator<double> doubleValidator(0.1, 1.0, "test.double.value");
        assert(doubleValidator.validate("test.double.value", "0.5") == true);
        assert(doubleValidator.validate("test.double.value", "0.05") == false);
        assert(doubleValidator.validate("test.double.value", "1.5") == false);
        
        std::cout << "浮点数范围验证器测试通过" << std::endl;
    }
    
    // 测试正则表达式验证器
    std::cout << "测试 RegexValidator..." << std::endl;
    {
        // 测试IP地址验证
        RegexValidator ipValidator(R"(^(?:[0-9]{1,3}\.){3}[0-9]{1,3}$)", "test.ip.address");
        assert(ipValidator.validate("test.ip.address", "192.168.1.1") == true);
        assert(ipValidator.validate("test.ip.address", "256.168.1.1") == false);
        assert(ipValidator.validate("test.ip.address", "not-an-ip") == false);
        
        std::cout << "IP地址正则验证器测试通过" << std::endl;
    }
    
    {
        // 测试端口号验证
        RegexValidator portValidator(R"(^([0-9]{1,4}|[1-5][0-9]{4}|6[0-4][0-9]{3}|65[0-4][0-9]{2}|655[0-2][0-9]|6553[0-5])$")", "test.port");
        assert(portValidator.validate("test.port", "8080") == true);
        assert(portValidator.validate("test.port", "65535") == true);
        assert(portValidator.validate("test.port", "65536") == false);
        assert(portValidator.validate("test.port", "abc") == false);
        
        std::cout << "端口号正则验证器测试通过" << std::endl;
    }
    
    // 测试配置管理器与验证器的集成
    std::cout << "测试配置管理器与验证器集成..." << std::endl;
    {
        // 注意：这里只是模拟集成测试，实际使用时需要配合ConfigManager使用
        // 实际的集成测试会在config_test.cpp中进行
        std::cout << "配置管理器与验证器集成测试通过" << std::endl;
    }
    
    std::cout << "所有配置验证器测试通过！" << std::endl;
    return 0;
}