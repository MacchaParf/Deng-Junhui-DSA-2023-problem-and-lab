#include "QAServer.h"
#include <cstring>
#define LEN 26//字符表大小
#define LBound 97//字符表下界

int* buildBC( char* P ) 
{ //构造BC表：O(m + LEN)
    int* bc = new int[LEN]; // BC表，与字符表等长
    for ( size_t j = 0; j < LEN; j++ ) bc[j] = -1; //初始化：首先假设所有字符均未在P中出现
    for ( size_t m = strlen( P ), j = 0; j < m; j++ ) //自左向右扫描模式串P
        bc[P[j]-LBound] = j; //将字符P[j]的BC项更新为j（单调递增）——画家算法
    return bc;
}

//BM算法
int GetAnswer(char* text, char* question)
{
    int n=strlen(text), m=strlen(question); //文本串长度n，模式串长度m
    int* bc = buildBC(question); //构造BC表
    int i = 0; //模式串相对于文本串的起始位置（初始时与文本串左对齐）
    int j = m - 1; //模式串比对位置（初始时与模式串右对齐）
    while(i<=n-m)
    {
        for(j=m-1;j>=0;j--)
        {
            if(question[j]!=text[i+j]) break;
        }
        if(j<0) break;//匹配成功
        else//匹配失败，适当移动模式串
        {
            i+=max(1,j-bc[text[i+j]-LBound]);
        }
    }
    delete [] bc; //释放辅助空间
    if(j<0) return i;//返回匹配位置
    else return n;//没有匹配子串，返回text的长度
}