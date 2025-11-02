#define _CRT_SECURE_NO_WARNINGS 1
#include "DICTIONARY_H.h"
#include <ctype.h>  // 用于字符大小写判断

// 1. 单词强制转换成小写字母（对应头文件声明）
void ToLowerCase(char* str) {
    if (str == NULL) return;  // 防止空指针访问
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] >= 'A' && str[i] <= 'Z') {
            str[i] += 32;  // ASCII码：大写转小写（差值32）
        }
    }
}

// 2. 初始化链表（对应头文件声明）
void ListInit(SortList* L) {
    if (L == NULL) {
        printf("初始化失败：链表指针无效！\n");
        exit(-1);  // 严重错误，终止程序
    }
    L->head = NULL;    // 头指针置空（空链表）
    L->length = 0;     // 初始长度为0
}

// 3. 输入多个单词（对应头文件声明）
void InputWords(SortList* L) {
    if (L == NULL) {
        printf("输入失败：链表未初始化！\n");
        return;
    }

    int n;
    printf("请输入要添加的单词数量（正整数）：");
    // 处理无效输入（如字母、负数）
    while (scanf("%d", &n) != 1 || n <= 0) {
        getchar();  // 清空缓冲区的无效字符
        printf("无效数量！请输入正整数：");
    }
    getchar();  // 清除输入后的换行符

    for (int i = 0; i < n; i++) {
        Word w;
        printf("\n===== 第 %d 个单词 =====\n", i + 1);
        
        // 输入英文单词（去换行符+转小写）
        printf("英文单词：");
        fgets(w.word, sizeof(w.word), stdin);
        w.word[strcspn(w.word, "\n")] = 0;  // 去除换行符
        ToLowerCase(w.word);                 // 统一小写
        
        // 输入词性（去换行符）
        printf("词性（如n. v.）：");
        fgets(w.partOfSpeech, sizeof(w.partOfSpeech), stdin);
        w.partOfSpeech[strcspn(w.partOfSpeech, "\n")] = 0;
        
        // 输入中文释义（去换行符）
        printf("中文释义：");
        fgets(w.ChineseMeaning, sizeof(w.ChineseMeaning), stdin);
        w.ChineseMeaning[strcspn(w.ChineseMeaning, "\n")] = 0;

        // 调用插入函数（自动按字典序排列）
        InsertWord(L, w);
    }
}

// 4. 链表排序（对应头文件声明，备用：插入已有序，可用于修改后重排）
void SortListByWord(SortList* L) {
    if (L == NULL || L->length < 2) return;  // 空链表或单节点无需排序

    // 冒泡排序（按单词字典序，忽略大小写）
    Node* p = NULL;
    int swapped;  // 标记是否发生交换（优化排序效率）
    do {
        swapped = 0;
        p = L->head;
        while (p->next != NULL) {
            // 比较相邻节点的单词（统一小写后比较）
            char currWord[50], nextWord[50];
            strcpy(currWord, p->data.word);
            strcpy(nextWord, p->next->data.word);
            ToLowerCase(currWord);
            ToLowerCase(nextWord);

            if (strcmp(currWord, nextWord) > 0) {
                // 交换节点数据（无需交换节点本身，简化逻辑）
                Word temp = p->data;
                p->data = p->next->data;
                p->next->data = temp;
                swapped = 1;  // 标记有交换
            }
            p = p->next;
        }
    } while (swapped);  // 无交换则排序完成

    printf("链表已按字典序排序！\n");
}

// 5. 插入单词（按字典序，去重，对应头文件声明）
void InsertWord(SortList* L, Word w) {
    if (L == NULL) {
        printf("插入失败：链表未初始化！\n");
        return;
    }

    // 步骤1：统一单词为小写（避免大小写重复）
    ToLowerCase(w.word);

    // 步骤2：检查单词是否已存在（去重）
    Node* check = L->head;
    while (check != NULL) {
        if (strcmp(check->data.word, w.word) == 0) {
            printf("插入失败：单词「%s」已存在！\n", w.word);
            return;
        }
        check = check->next;  // 移动指针，避免死循环
    }

    // 步骤3：分配新节点内存
    Node* newNode = (Node*)malloc(sizeof(Node));
    if (newNode == NULL) {
        printf("插入失败：内存分配不足！\n");
        return;
    }
    newNode->data = w;    // 存入单词数据
    newNode->next = NULL; // 新节点初始无后续节点

    // 步骤4：按字典序找插入位置（prev前驱指针，curr当前指针）
    Node* prev = NULL;
    Node* curr = L->head;
    while (curr != NULL && strcmp(curr->data.word, w.word) < 0) {
        prev = curr;  // 前驱指针跟随当前节点后移
        curr = curr->next;
    }

    // 步骤5：插入新节点（覆盖3种场景）
    if (prev == NULL) {
        // 场景1：空链表或新单词最小（插入到头部）
        newNode->next = L->head;
        L->head = newNode;
    } else {
        // 场景2/3：插入到中间或尾部
        newNode->next = curr;
        prev->next = newNode;
    }

    // 步骤6：更新链表长度
    L->length++;
    printf("插入成功：单词「%s」已添加！\n", w.word);
}

// 6. 显示单词（对应头文件声明，显示所有单词）
void DisplayWords(SortList* L) {
    if (L == NULL) {
        printf("显示失败：链表未初始化！\n");
        return;
    }
    if (L->head == NULL) {
        printf("显示失败：链表为空，无单词可显示！\n");
        return;
    }

    Node* curr = L->head;
    printf("\n===== 词典内容（共%d个单词）=====\n", L->length);
    printf("%-20s %-10s %s\n", "英文单词", "词性", "中文释义");
    printf("--------------------------------------------------------\n");
    while (curr != NULL) {
        printf("%-20s %-10s %s\n",
               curr->data.word,
               curr->data.partOfSpeech,
               curr->data.ChineseMeaning);
        curr = curr->next;  // 移动指针遍历所有节点
    }
}

// 7. 查找单词（模糊/精确，对应头文件声明）
void FindWord(SortList* L, const char* target) {
    if (L == NULL) {
        printf("查找失败：链表未初始化！\n");
        return;
    }
    if (target == NULL || strlen(target) == 0) {
        printf("查找失败：关键词不能为空！\n");
        return;
    }

    // 步骤1：统一关键词为小写（与链表单词格式对齐）
    char lowerTarget[50];
    strcpy(lowerTarget, target);
    ToLowerCase(lowerTarget);

    // 步骤2：选择查找模式（循环处理无效选择，避免递归溢出）
    int choice;
    do {
        printf("\n===== 查找模式选择 =====\n");
        printf("查找关键词：%s\n", lowerTarget);
        printf("1. 模糊查找（包含关键词）\n2. 精确查找（完全匹配）\n");
        printf("请输入选择（1/2）：");
        // 处理非数字输入
        while (scanf("%d", &choice) != 1) {
            getchar();  // 清空无效字符
            printf("无效输入！请输入1或2：");
        }
        getchar();  // 清除换行符
    } while (choice != 1 && choice != 2);

    // 步骤3：执行查找
    Node* curr = L->head;
    int isFound = 0;  // 标记是否找到结果
    printf("\n===== 查找结果 =====\n");

    if (choice == 1) {  // 模糊查找（包含关键词）
        while (curr != NULL) {
            if (strstr(curr->data.word, lowerTarget) != NULL) {
                printf("单词：%s | 词性：%s | 释义：%s\n",
                       curr->data.word, curr->data.partOfSpeech, curr->data.ChineseMeaning);
                isFound = 1;
            }
            curr = curr->next;
        }
    } else {  // 精确查找（完全匹配）
        while (curr != NULL) {
            if (strcmp(curr->data.word, lowerTarget) == 0) {
                printf("单词：%s | 词性：%s | 释义：%s\n",
                       curr->data.word, curr->data.partOfSpeech, curr->data.ChineseMeaning);
                isFound = 1;
                break;  // 精确查找找到即退出
            }
            curr = curr->next;
        }
    }

    // 步骤4：提示结果
    if (!isFound) {
        printf("未找到匹配的单词！\n");
    }
    printf("查找结束。\n");
}

// 8. 删除单词（对应头文件声明）
void DeleteWord(SortList* L, const char* target) {
    if (L == NULL) {
        printf("删除失败：链表未初始化！\n");
        return;
    }
    if (L->head == NULL) {
        printf("删除失败：链表为空，无单词可删！\n");
        return;
    }
    if (target == NULL || strlen(target) == 0) {
        printf("删除失败：关键词不能为空！\n");
        return;
    }

    // 步骤1：统一关键词为小写
    char lowerTarget[50];
    strcpy(lowerTarget, target);
    ToLowerCase(lowerTarget);

    // 步骤2：遍历链表找目标节点（prev前驱，curr当前）
    Node* prev = NULL;
    Node* curr = L->head;
    while (curr != NULL) {
        if (strcmp(curr->data.word, lowerTarget) == 0) {
            // 步骤3：删除节点（覆盖3种场景）
            if (prev == NULL) {
                // 场景1：删除头节点
                L->head = curr->next;
            } else {
                // 场景2/3：删除中间/尾节点
                prev->next = curr->next;
            }
            // 步骤4：释放被删除节点的内存（避免泄漏）
            free(curr);
            // 步骤5：更新链表长度
            L->length--;
            printf("删除成功：单词「%s」已移除！\n", lowerTarget);
            return;
        }
        // 未找到，移动指针继续遍历
        prev = curr;
        curr = curr->next;
    }

    // 步骤6：未找到目标
    printf("删除失败：单词「%s」不存在！\n", lowerTarget);
}

// 9. 保存单词到文件（对应头文件声明）
void SaveToFile(SortList* L, const char* filename) {
    if (L == NULL) {
        printf("保存失败：链表未初始化！\n");
        return;
    }
    if (L->head == NULL) {
        printf("保存失败：链表为空，无单词可保存！\n");
        return;
    }
    if (filename == NULL || strlen(filename) == 0) {
        printf("保存失败：文件名不能为空！\n");
        return;
    }

    // 步骤1：打开文件（写入模式，覆盖原有内容）
    FILE* fp = fopen(filename, "w");
    if (fp == NULL) {
        perror("保存失败：文件打开错误");  // 提示具体错误（如权限不足）
        return;
    }

    // 步骤2：写入文件（格式：单词 词性 释义，用|分隔便于读取）
    Node* curr = L->head;
    while (curr != NULL) {
        fprintf(fp, "%s|%s|%s\n",
                curr->data.word,
                curr->data.partOfSpeech,
                curr->data.ChineseMeaning);
        curr = curr->next;
    }

    // 步骤3：关闭文件
    fclose(fp);
    printf("保存成功：单词已写入文件「%s」！\n", filename);
}

// 10. 从文件加载单词（对应头文件声明）
SortList* LoadFromFile(const char* filename) {
    if (filename == NULL || strlen(filename) == 0) {
        printf("加载失败：文件名不能为空！\n");
        return NULL;
    }

    // 步骤1：打开文件（只读模式）
    FILE* fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("加载失败：文件打开错误");  // 提示具体错误（如文件不存在）
        return NULL;
    }

    // 步骤2：分配SortList内存并初始化
    SortList* L = (SortList*)malloc(sizeof(SortList));
    if (L == NULL) {
        printf("加载失败：内存分配不足！\n");
        fclose(fp);  // 打开的文件必须关闭，避免资源泄漏
        return NULL;
    }
    ListInit(L);  // 调用初始化函数，置空head和length

    // 步骤3：读取文件内容并解析
    char line[200];  // 存储每一行的内容（足够容纳单词+词性+释义）
    while (fgets(line, sizeof(line), fp) != NULL) {
        // 去除行尾的换行符（避免解析时包含\n）
        line[strcspn(line, "\n")] = 0;

        // 按|分隔解析（匹配SaveToFile的写入格式）
        Word w;
        char* token = strtok(line, "|");  // 解析英文单词

        // 检查格式合法性（避免文件内容错乱导致崩溃）
        if (token == NULL) continue;
        strncpy(w.word, token, sizeof(w.word)-1);
        w.word[sizeof(w.word)-1] = 0;  // 确保字符串结尾有\0（避免越界）

        token = strtok(NULL, "|");  // 解析词性
        if (token == NULL) continue;
        strncpy(w.partOfSpeech, token, sizeof(w.partOfSpeech)-1);
        w.partOfSpeech[sizeof(w.partOfSpeech)-1] = 0;

        token = strtok(NULL, "|");  // 解析中文释义
        if (token == NULL) {
            w.ChineseMeaning[0] = 0;  // 无释义时置空
        } else {
            strncpy(w.ChineseMeaning, token, sizeof(w.ChineseMeaning)-1);
            w.ChineseMeaning[sizeof(w.ChineseMeaning)-1] = 0;
        }

        // 步骤4：将解析的单词插入链表（自动按字典序排列）
        InsertWord(L, w);
    }

    // 步骤5：关闭文件并返回
    fclose(fp);
    printf("加载成功：从文件「%s」读取到%d个单词！\n", filename, L->length);
    return L;
}

// 11. 释放链表内存（对应头文件声明，彻底释放所有资源）
void FreeList(SortList* L) {
    if (L == NULL) return;  // 空指针无需处理

    // 步骤1：释放所有节点内存
    Node* curr = L->head;
    while (curr != NULL) {
        Node* temp = curr;  // 暂存当前节点
        curr = curr->next;  // 移动到下一个节点
        free(temp);         // 释放暂存的节点
    }

    // 步骤2：释放SortList本身的内存
    free(L);
    printf("内存释放成功：所有资源已回收！\n");
}

// 12. 修改单词（对应头文件声明，替换目标单词为新内容）
void ModifyWord(SortList* L, const char* target, Word newWord) {
    if (L == NULL) {
        printf("修改失败：链表未初始化！\n");
        return;
    }
    if (L->head == NULL) {
        printf("修改失败：链表为空，无单词可修改！\n");
        return;
    }
    if (target == NULL || strlen(target) == 0) {
        printf("修改失败：关键词不能为空！\n");
        return;
    }

    // 步骤1：统一关键词和新单词为小写（保持格式一致）
    char lowerTarget[50];
    strcpy(lowerTarget, target);
    ToLowerCase(lowerTarget);
    ToLowerCase(newWord.word);

    // 步骤2：遍历链表找目标单词
    Node* curr = L->head;
    while (curr != NULL) {
        if (strcmp(curr->data.word, lowerTarget) == 0) {
            // 步骤3：检查新单词是否与其他单词重复（若修改了英文单词）
            if (strcmp(lowerTarget, newWord.word) != 0) {
                Node* check = L->head;
                while (check != NULL) {
                    if (strcmp(check->data.word, newWord.word) == 0) {
                        printf("修改失败：新单词「%s」已存在！\n", newWord.word);
                        return;
                    }
                    check = check->next;
                }
            }

            // 步骤4：替换单词内容（覆盖所有字段）
            strncpy(curr->data.word, newWord.word, sizeof(curr->data.word)-1);
            strncpy(curr->data.partOfSpeech, newWord.partOfSpeech, sizeof(curr->data.partOfSpeech)-1);
            strncpy(curr->data.ChineseMeaning, newWord.ChineseMeaning, sizeof(curr->data.ChineseMeaning)-1);
            // 确保字符串结尾有\0
            curr->data.word[sizeof(curr->data.word)-1] = 0;
            curr->data.partOfSpeech[sizeof(curr->data.partOfSpeech)-1] = 0;
            curr->data.ChineseMeaning[sizeof(curr->data.ChineseMeaning)-1] = 0;

            // 步骤5：若修改了英文单词，需重新排序（保持字典序）
            if (strcmp(lowerTarget, newWord.word) != 0) {
                SortListByWord(L);
            }

            printf("修改成功：单词「%s」已更新为「%s」！\n", lowerTarget, newWord.word);
            return;
        }
        curr = curr->next;
    }

    // 步骤6：未找到目标单词
    printf("修改失败：单词「%s」不存在！\n", lowerTarget);
}