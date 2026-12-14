---
name: embedded-c-cpp-style
description: 按用户的个人规范编写、修改和审查嵌入式 Linux、单片机及 Qt 5.15 项目的 C/C++ 代码，涵盖命名、排版、头文件和 Qt 信号槽规则。
---

# C/C++ 个人编码规范

用于嵌入式 Linux、单片机和 Qt 5.15 项目。C 与 C++ 共用以下风格，Qt 特殊命名按下文执行。

## 应用范围

- 只整理本次新增和修改的代码，不为统一风格扩大修改到整个函数或文件。
- 保留接口要求的名称；重写 Qt 虚函数时保留原名，如 `paintEvent`。
- 沿用项目的编译器和 C++ 标准配置，满足 Qt 5.15 及目标工具链的兼容要求；不要仅凭 Qt 版本自行指定或升级 C++ 标准。
- 未规定的细节沿用项目已有约定，不把示例推断为新的强制规则。

## 命名

| 对象 | 规则 | 示例 |
| --- | --- | --- |
| 普通函数 | 小写加下划线 | `read_sensor_data` |
| 普通变量、局部变量、参数、结构体字段 | 小写加下划线，不加类型前缀 | `sample_count`、`buffer` |
| 全局变量 | `g_` 前缀 | `g_sample_count` |
| 类成员变量 | `m_` 前缀 | `m_sample_count` |
| 常量，包括 const / constexpr | 小写加下划线，不加 `g_` | `max_buffer_size` |
| 类名 | 全小写，不加下划线 | `adcdevice` |
| 结构体类型 | 小写加下划线，以 `_t` 结尾 | `adc_channel_t` |
| 枚举类型 | 全大写加下划线，不加 `_t` | `DEVICE_STATE` |
| 枚举值、宏 | 全大写加下划线 | `DEVICE_STATE_IDLE`、`MAX_BUFFER_SIZE` |
| 文件名 | 小写加下划线，头文件用 `.h` | `adc_device.c`、`adc_device.cpp`、`adc_device.h` |

仅供当前源文件使用的全局变量加 `static`，保留 `g_`。

## 排版

- 使用 4 个空格缩进，每行不超过 120 字符。长表达式和调用按语义换行。
- 函数与类的左大括号换行；类的 `public:`、`protected:`、`private:` 等访问标签不缩进。
- `while` 的左大括号换行；其他控制语句的左大括号不换行。
- 控制关键字与左圆括号之间不加空格；右圆括号与同一行的左大括号之间不加空格，如 `if(condition){`、`for(...){`、`switch(state){`。
- 控制语句即使只有一条语句也必须写大括号。
- `else` 紧贴前一右大括号，使用 `}else{` 和 `}else if(condition){`。
- `switch` 的 `case` / `default` 缩进一级，分支内容再缩进一级。
- 运算符两侧留空格，但 `for` 循环头部的运算符两侧不留空格。前后缀自增、取地址、解引用、成员访问等按其语法书写，不机械添加空格。
- 逗号后留一个空格。
- 指针 `*` 和引用 `&` 靠近变量名；作为返回类型时靠近函数名，如 `uint8_t *get_buffer(void)`。
- 两个函数之间空一行。
- 允许一行声明多个变量；指针声明需保证每个变量的类型正确。

```c
static int g_sample_count = 0;

void read_sensor(void)
{
    if(is_ready){
        start_sample();
    }else if(has_error){
        reset_device();
    }else{
        stop_sample();
    }

    for(int i=0; i<count; i++){
        total_value += sample_values[i];
    }

    while(is_busy)
    {
        wait_sample();
    }

    switch(state){
        case DEVICE_STATE_IDLE:
            start_sample();
            break;
        default:
            break;
    }
}
```

## 结构体、枚举和类

结构体采用 `typedef struct{ ... }type_t;`，枚举采用 `typedef enum{ ... }TYPE;`。左大括号前、右大括号与类型名之间不留空格。

```c
typedef struct{
    pin_info_t pin;
    uint8_t channel;
    uint32_t sample_time;
}adc_channel_t;

typedef enum{
    DEVICE_STATE_IDLE,
    DEVICE_STATE_RUNNING,
    DEVICE_STATE_ERROR
}DEVICE_STATE;
```

```cpp
class adcdevice
{
public:
    void start_sample(void);

private:
    int m_sample_count;
};
```

## 声明和类型

- C 和 C++ 的无参数普通函数都显式写 `(void)`。
- C 的空指针用 `NULL`，C++ 用 `nullptr`。
- 变量尽量声明时初始化，放在首次使用附近；已有可计算的初值时直接使用该值。
- 寄存器、协议及需要确定位宽的数据用 `uint8_t`、`uint16_t`、`uint32_t` 等固定宽度类型。
- 普通计数、循环下标允许用 `int`，内存大小用 `size_t`。

## 头文件

引用按以下顺序分组，组间空一行：

1. 当前源文件对应的头文件（如有）。
2. Qt 头文件。
3. C / C++ 标准库头文件。
4. 其他第三方库与项目内部头文件，放在同一组；第三方库在前，项目内部在后。

每个组内按字母排序；第四组分别在第三方库、项目内部两个部分中按字母排序，以保持先后顺序。项目内部头文件用双引号，标准库和外部库用尖括号。

```cpp
#include "adc_device.h"

#include <QObject>
#include <QTimer>

#include <stdint.h>
#include <vector>

#include <third_party.h>
#include "board_config.h"
#include "driver/adc.h"
```

使用宏保护，不使用 `#pragma once`。保护宏由文件名大写、点替换为下划线得到，不添加目录前缀。

```c
#ifndef ADC_DEVICE_H
#define ADC_DEVICE_H

/* 声明 */

#endif /* ADC_DEVICE_H */
```

## 宏

相邻宏定义的值使用空格对齐。带参数宏的参数和整个表达式都加括号。

```c
#define MAX_BUFFER_SIZE 256
#define ADC_BASE_ADDR   0x40000000U
#define BIT_MASK(bit)   (1U << (bit))
```

## 注释

在源文件中新增一个功能或一组同类函数时，在该功能或该组的第一个函数前添加以下分隔注释：

```c
//----------------------------------------------------------------------------------------------------explain
```

保留 `//` 后的 100 个连字符，将 `explain` 替换为简短中文功能说明，说明紧贴连字符，不插入空格。同组后续函数不重复添加。这是功能分组注释，不受下述“默认不写函数注释”的限制。说明保持简短，使整行不超过 120 字符。

注释使用中文。默认不写函数注释；用户明确要求时使用 Doxygen 样式，按函数实际情况写说明、参数及返回值。

```c
/**
 * @brief 读取 ADC 采样值
 * @param channel 通道编号
 * @param value 接收采样值的指针
 * @return 0 表示成功，负数表示失败
 */
int adc_read(uint8_t channel, uint16_t *value);
```

## Qt 特殊规则

- Qt 类构造函数的冒号初始化列表只允许基类初始化，如 `QWidget(parent)`；不得在其中初始化任何成员变量或控件。成员变量赋值、控件创建放在构造函数体内，例如 `m_start = new QPushButton(QStringLiteral("开始"), this);`，禁止写成 `m_start(new QPushButton(...))`。此规则仅针对 Qt 类，不扩展到普通 C++ 类。如果成员因语言约束必须使用初始化列表（如引用成员、const 成员），先指出冲突并确认设计，不生成无法编译的赋值代码。
- 自定义信号使用 `sig_` 加小写下划线名称，如 `sig_sample_ready`。
- 自定义槽函数使用 `slt_` 加小写下划线名称，如 `slt_start_sample`。
- 新 Qt Designer 控件名只表达用途，全小写且不加下划线，不添加控件类型，例如 `start`、`sampleinterval`。
- 已有 `.ui` 文件的控件名保持原样。
- Qt 要求的重写函数名称保留原名，参数与函数体仍遵循本规范。

## 完成前检查

检查本次新增及修改部分的命名、控制语句括号、缩进、行长、头文件顺序和 Qt 特殊规则；避免为满足格式要求修改无关代码。不要声称已运行未实际执行的编译或检查。
