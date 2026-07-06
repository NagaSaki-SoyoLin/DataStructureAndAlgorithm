# HITSZ 数据结构与算法

哈尔滨工业大学（深圳）数据结构与算法课程源码，使用 C 语言实现，涵盖课堂讲义代码、课后作业和实验题目。

## 项目结构

```
.
├── CMakeLists.txt              # CMake 构建配置
├── main.c                      # 程序入口
└── src/
    ├── lecture/                # 课堂代码
    │   ├── lectureI/           # 线性表、栈、队列、串
    │   ├── lectureII/          # 数组、稀疏矩阵、广义表
    │   ├── lectureIII/         # 二叉树、树与森林、哈夫曼树
    │   ├── lectureIV/          # 十大排序算法
    │   └── lectureV/           # 图的存储结构
    ├── homework/               # 课后作业
    │   └── homeworkI/
    └── laboratory/             # 实验
        ├── laboratoryI/        # 线性结构实验
        ├── laboratoryII/       # 树结构实验
        ├── laboratoryIII/      # 图与搜索实验
        └── laboratoryIV/       # 查找与排序实验
```

## 内容概览

### 课堂代码 (lecture)

| 章节 | 内容 | 实现 |
|------|------|------|
| **lectureI** | 线性结构 | 顺序表、单链表、双向链表、顺序栈、链栈、顺序队列、链队列、定长串、堆串、块链串 |
| **lectureII** | 数组与广义表 | 数组、三元组稀疏矩阵、广义表 |
| **lectureIII** | 树与二叉树 | 二叉树、线索二叉树、双亲表示法、孩子表示法、孩子兄弟表示法、哈夫曼树 |
| **lectureIV** | 排序 | 直接插入排序、折半插入排序、链表插入排序、希尔排序、冒泡排序、选择排序、堆排序、基数排序、归并排序、快速排序 |
| **lectureV** | 图 | 邻接矩阵、邻接表、十字链表、邻接多重表 |

### 实验 (laboratory)

| 实验 | 题目 |
|------|------|
| **laboratoryI** | 纸牌游戏、图书管理系统、火车车厢排序 |
| **laboratoryII** | 构建二叉树、二叉树染色、二叉树最大路径和、二叉树镜像核心 |
| **laboratoryIII** | 疯狂的采药、信封嵌套、迷宫寻路与计数、带约束的最优价值路径 |
| **laboratoryIV** | 布隆过滤器、数字排序、二叉搜索树子树查询、二维矩阵搜索 |

## 构建运行

本项目使用 CMake 构建，要求 CMake ≥ 4.1。

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

> `main.c` 为通用入口文件，编译前请将需要运行的源文件内容替换到 `main.c` 中，或修改 `CMakeLists.txt` 中的 `add_executable` 配置。

## 许可

本项目仅用于学习交流。
