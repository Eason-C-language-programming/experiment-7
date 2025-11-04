#define _CRT_SECURE_NO_WARNINGS 1
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "DICTIONARY_H.h"

#define FILE_NAME "dictionary.txt"

void clearScreen()
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

int main()
{
    SortList* dictionary = NULL;
    int choice = 0;
    char target[50];
    Word newWord;
    clock_t start, end;
    double load_time;
    printf("加载词典中...\n");
    start = clock();
    dictionary = LoadFromFile(FILE_NAME);
    end = clock();
    load_time = (double)(end - start) / CLOCKS_PER_SEC; 
    if (dictionary == NULL)
    {
        dictionary = (SortList*)malloc(sizeof(SortList));
        if (dictionary == NULL)
        {
            printf("内存分配失败！\n");
            return -1;
        }
        ListInit(dictionary);
        printf("未找到词典文件，新建空词典！\n");
        printf("加载时间：%.3f秒\n", load_time);
    }
    else
    {
        printf("词典加载成功！共有%d个单词。\n", dictionary->length);
        printf("加载时间：%.3f秒\n", load_time);
    }
    
    printf("欢迎使用英语词典管理系统！\n");

    while (1)
    {
        printf("\n========== 主菜单 ==========\n");
        printf("1. 显示所有单词\n");
        printf("2. 查找单词\n");
        printf("3. 插入单词\n");
        printf("4. 删除单词\n");
        printf("5. 批量输入单词\n");
        printf("6. 修改单词\n");
        printf("7. 筛选保存(a,c,e,f单词)\n");
        printf("8. 排序单词\n");
        printf("9. 退出系统\n");
        printf("请输入您的选择：");

        if (scanf("%d", &choice) != 1)
        {
            printf("输入错误，请重新输入！\n");
            while (getchar() != '\n')
                ;
            continue;
        }
        getchar();

        clearScreen();

        switch (choice)
        {
        case 1:
            DisplayWords(dictionary);
            break;

        case 2:
            printf("请输入要查找的单词：");
            fgets(target, sizeof(target), stdin);
            target[strcspn(target, "\n")] = '\0';
            if (strlen(target) > 0)
            {
                FindWord(dictionary, target);
            }
            else
            {
                printf("输入不能为空！\n");
            }
            break;

        case 3:
            printf("请输入单词：");
            fgets(newWord.word, sizeof(newWord.word), stdin);
            newWord.word[strcspn(newWord.word, "\n")] = '\0';

            printf("请输入词性：");
            fgets(newWord.partOfSpeech, sizeof(newWord.partOfSpeech), stdin);
            newWord.partOfSpeech[strcspn(newWord.partOfSpeech, "\n")] = '\0';

            printf("请输入中文意思：");
            fgets(newWord.ChineseMeaning, sizeof(newWord.ChineseMeaning), stdin);
            newWord.ChineseMeaning[strcspn(newWord.ChineseMeaning, "\n")] = '\0';

            InsertWord(dictionary, newWord);
            break;

        case 4:
            printf("请输入要删除的单词：");
            fgets(target, sizeof(target), stdin);
            target[strcspn(target, "\n")] = '\0';
            if (strlen(target) > 0)
            {
                DeleteWord(dictionary, target);
            }
            else
            {
                printf("输入不能为空！\n");
            }
            break;

        case 5:
            InputWords(dictionary);
            break;

        case 6:
            printf("请输入要修改的单词：");
            fgets(target, sizeof(target), stdin);
            target[strcspn(target, "\n")] = '\0';

            printf("请输入新的词性：");
            fgets(newWord.partOfSpeech, sizeof(newWord.partOfSpeech), stdin);
            newWord.partOfSpeech[strcspn(newWord.partOfSpeech, "\n")] = '\0';

            printf("请输入新的中文意思：");
            fgets(newWord.ChineseMeaning, sizeof(newWord.ChineseMeaning), stdin);
            newWord.ChineseMeaning[strcspn(newWord.ChineseMeaning, "\n")] = '\0';

            ModifyWord(dictionary, target, newWord);
            break;

        case 7:
            SelectWordsSaveToFile(dictionary, "selected_words.txt");
            break;

        case 8:
            SortListByWord(dictionary);
            break;

        case 9:
            printf("正在保存数据...\n");
            SaveToFile(dictionary, FILE_NAME);
            FreeList(dictionary);
            printf("谢谢使用！再见！\n");
            return 0;

        default:
            printf("无效选择，请重新输入1-9！\n");
            break;
        }

        if (choice != 9)
        {
            printf("\n按回车键继续...");
            getchar();
            clearScreen();
        }
    }

    return 0;
}