# APD 数据分析工具

本目录包含用于分析 APD（雪崩光电二极管）数据的比较和分析工具。

## 文件说明

### 1. `apd_vr_group.cxx`
**功能：** 按击穿电压（Vr）对 APD 进行分组

- 从工厂测试数据中读取 APD 编号和 Vr 值
- 排除指定的异常 APD（6941, 6956, 6961, 6966, 6972）
- 按 Vr 值升序排序，将 APD 分成三组（每组约32个）
- 计算每组的统计量（均值、方差、标准差）
- 生成 Vr 分布直方图和分组数据树

**输入文件：**
- `../data/factory/apd_8664_factory.root`（树：`apdTree`）

**输出文件：**
- `../result/apd_vr_group.root`
  - 直方图：`hist_group1`, `hist_group2`, `hist_group3`
  - 数据树：`apd_groups`（包含 GroupID, APDNo, Vr）

---

### 2. `apdNo_distinct.cxx`
**功能：** 比较两个数据源中的 APD 编号差异

- 比较工厂测试数据和 204 测试数据中的 APDNo
- 找出只在其中一个文件中存在的 APD 编号
- 统计共同值和差异值

**输入文件：**
- `../data/factory/apd_8664_factory.root`（树：`apdTree`）
- `../data/204test/apd_8664_204test.root`（树：`ProcessedTree`）

**输出：**
- 控制台输出比较结果和统计信息

---

### 3. `compareTestFactory.cxx`
**功能：** 比较工厂测试和 204 测试的电流值差异

- 按 APDNo 匹配两个数据源的记录
- 计算电流差值（ProcessedId - FactoryId）
- 生成差值分布直方图
- 识别在 204test 中存在但 factory 中不存在的 APD

**输入文件：**
- `../data/factory/apd_8664_factory.root`（树：`apdTree`）
- `../data/204test/apd_8664_204test.root`（树：`ProcessedTree`）

**输出文件：**
- `../result/compare_result.root`
  - 直方图：`hIdDiff`（电流差值分布）
  - 数据树：`NotInFactory`（未匹配的 APD 列表）

---

## 编译和运行

### 编译
```bash
# 编译单个文件
g++ -o apd_vr_group apd_vr_group.cxx `root-config --cflags --libs`
g++ -o apdNo_distinct apdNo_distinct.cxx `root-config --cflags --libs`
g++ -o compareTestFactory compareTestFactory.cxx `root-config --cflags --libs`
```

### 运行
```bash
./apd_vr_group
./apdNo_distinct
./compareTestFactory
```

## 依赖

- ROOT 框架（用于处理 ROOT 文件）
- C++ 标准库

## 目录结构

脚本假设以下目录结构：
```
2511_apdDarkCurrent/
├── anaCompare/          # 本目录（分析脚本）
├── data/                # 数据目录
│   ├── factory/         # 工厂测试数据
│   └── 204test/         # 204测试数据
└── result/              # 结果输出目录
```

## 注意事项

- 运行前请确保输入文件路径正确
- 输出文件会覆盖同名的现有文件
- 脚本需要在 `anaCompare/` 目录下运行，使用相对路径访问 `data/` 和 `result/` 目录
