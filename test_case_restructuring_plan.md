# test_case目录四层架构重组计划

## 当前状况
当前test_case目录按照功能模块组织，而非按照四层架构。根据项目要求，需要将test_case目录也按照四层架构进行组织。

## 四层架构对应关系
根据src目录的结构，test_case目录应重组为：

1. **api层**：测试API接口相关代码
2. **application层**：测试应用服务和用例
3. **domain层**：测试领域模型和服务
4. **infrastructure层**：测试基础设施组件
5. **presentation层**：测试UI和状态管理（如有）

## 重组计划

### 1. 创建新目录结构
```
test_case/
├── api/
├── application/
├── domain/
├── infrastructure/
├── presentation/
├── integration/  # 保留现有集成测试目录
├── mocks/        # 保留现有mock目录
└── utils/        # 通用测试工具
```

### 2. 文件迁移方案

| 当前位置 | 目标位置 | 文件 |
|---------|---------|------|
| communication/ | infrastructure/communication/ | communication_interface_test.cpp, mock_communication.cpp |
| errorhandling/ | infrastructure/errorhandling/ | 所有error handling相关测试文件 |
| eventbus/ | infrastructure/eventbus/ | 所有event bus相关测试文件 |
| logging/ | infrastructure/logging/ | 所有logging相关测试文件 |
| shm/ | infrastructure/persistence/ | 所有shared memory相关测试文件 |
| domain/ | domain/ | 保留现有domain目录内容 |
| coverage/ | 分散到对应模块的coverage子目录 | infra_coverage_test.cpp等 |
| mocks/ | mocks/ | 保留现有mock文件 |

### 3. 迁移步骤
1. 创建新的目录结构
2. 移动测试文件到对应目录
3. 更新CMakeLists.txt文件以反映新的目录结构
4. 运行测试确保一切正常

### 4. 注意事项
- 确保更新所有包含路径
- 确保更新所有构建脚本
- 确保所有测试仍然能够正常运行