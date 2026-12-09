# 学生信息管理（C 语言 · 链表实现）

一个用 C 语言写的学生信息管理小练习，数据全部用**单链表**存储，通过控制台菜单/函数调用来录入学期、学生和成绩。

> 说明：这个仓库是学习过程中的一个阶段性版本，目前只有各个功能函数，还没有写 `main()` 主函数，所以**单独编译会提示缺少 main**。等补充完主函数就可以完整运行。

## 功能

| 函数 | 作用 |
| --- | --- |
| `insertsemi()` | 建立学期链表（学期号 + 学期名，自动去重） |
| `insert_stu()` | 建立学生链表（学号、班级、姓名，自动去重） |
| `insert_score()` | 为指定学期、指定班级的学生添加成绩（语文/数学/英语/计算机），自动计算总分与平均分 |
| `edit_grade()` | 修改某个学期里某个学生的各科成绩 |

## 数据结构

```
struct semi  ── 学期：semi_id、semi_name、grade_head（成绩链表头）、next
struct stu   ── 学生：num、clas、stuname、nextstu
struct grade ── 成绩：num、ch_score、ma_score、en_score、com_score、sum、ave、next
```

## 编译与运行

需要先装一个 C 编译器（Windows 上推荐 MinGW-w64 / gcc）。

```bash
# 编译（补上 main 函数后即可完整运行）
gcc 学生信息管理.c -o student

# 运行
./student
```

如果只是想检查语法（没有 main 时会报 undefined reference to `main`，属正常现象）：

```bash
gcc -c 学生信息管理.c
```

## 文件

- `学生信息管理.c` —— 源代码（UTF-8 编码）

## 待改进

- [ ] 补上 `main()` 菜单，把 4 个功能串起来
- [ ] 增加删除、查询、按成绩排序、打印所有成绩等功能
- [ ] 程序退出前释放链表内存
- [ ] 输入用 `scanf` 读取，输入非数字时会进入死循环，可改为先读字符串再解析
