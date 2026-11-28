#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <string.h>
typedef struct{
char name[200];//文件名
char *text;//文档内容
long size;//字节数
}Document;
typedef struct{
Document *docs;//一堆文档
int count;//几篇
}Corpus;
char *load(char *path);//char只能放一个字符，c语言不能返回数组，所以只能使用指针来得到地址
int list(char* dir,char name[][200],int max);
Corpus *corpus_load_dir(char *dir);
void corpus_free(Corpus *c);
void corpus_stats(Corpus *c);
int main(){
char dir[500];
printf("Please enter the folder path.\n");
scanf("%499s",dir);//得到文件夹地址
Corpus *c = corpus_load_dir(dir);//调用corpus_load_dir函数，会返回一个Corpus
if(c == 0){//文件夹打不开
    printf("load failed\n");
    return 1;
}
corpus_stats(c);//统计一下读了多少
corpus_free(c);//释放内存
    return 0;
}
Corpus *corpus_load_dir(char *dir){   //自定义函数主体（corpus_load_dir） 将整个文件夹的文档存入内存
char name[200][200];
int count = list(dir,name,200);//调用list函数  会接收来自list函数的返回值
if(count == 0){
    return 0;
}
Corpus *c = malloc(sizeof(Corpus));//开辟一个Corpus，c的指针指向这个地方
if(c == 0){
    return 0;
}
c->docs = malloc(sizeof(Document) * count);//开辟count个Document
if(c->docs == 0){
    free(c);   //释放内存
    return 0;
}
c->count = 0;
for(int i = 0; i < count; i++){   //把每一篇读进来
char full[800];
sprintf(full, "%s\\%s", dir, name[i]);//拼完整路径
char *text = load(full);  //调用函数，之后会返回一个装着文档内容的地址
if(text == 0){   //防止文件不存在
    continue;
}
int k = c->count;
strcpy(c->docs[k].name, name[i]); //复制文件名
c->docs[k].text = text;//内容存进去
c->docs[k].size = strlen(text);//记录大小
c->count = c->count + 1;
}
return c;      //这个函数将c返回上去，此时c指向一个装满文档的Corpus
}
void corpus_free(Corpus *c){
if(c == 0){
    return;
}
for(int i = 0; i < c->count; i++){
    free(c->docs[i].text);   //释放每一篇的内容
}
free(c->docs);   //释放装文档的数组
free(c);   //释放Corpus本身
}
void corpus_stats(Corpus *c){   //统计函数
long total = 0;
for(int i = 0; i < c->count; i++){
    total = total + c->docs[i].size;
}
printf("documents: %d\n", c->count);
printf("total bytes: %ld\n", total);
if(c->count > 0){
    printf("average: %ld bytes\n", total / c->count);
}
printf("\nfirst 5 documents:\n");
int show = c->count < 5 ? c->count : 5;
for(int i = 0; i < show; i++){
    printf("%s  %ld bytes\n", c->docs[i].name, c->docs[i].size);
}
}
char *load(char *path){   //自定义函数主体（load） 将文件存入内存
    //在这个函数中有file和File两个不同的指针变量，file指向的是真正文件的地址
    //                                         File指向的是内存的地址
    FILE *file = fopen(path,"r");  //file open，r：只读取
  if(file == 0){     //防止文件不存在
        return 0;
    }
char *File = malloc(100000 + 1);//开辟了一个10万格的地址，File的指针指向这个地方（多留1格给'\0'）
  if(File ==0){
        fclose(file);   //释放内存
        return 0;
    }
long Store = fread(File,1,100000,file);  //将文件内容存入开辟的内存
  File[Store]='\0';    //将文件封口
 fclose(file);     //释放内存
 return File;      //这个函数将File返回上去，此时File指向一个内存中装满文件的地址
}
int list(char* dir,char name[][200],int max){  //另外一个自定义函数
DIR* d = opendir(dir);   //打开文件的目录，dir在这里指向地址，地址里面是目录，
                         //d 可以进行一个记录的作用，可以知道读到哪里了
if(d==0){   //文件目录找不到
    printf("fail to open\n");
    return 0;
}
struct dirent* e;    //结构体指针
int n=0;
while((e = readdir(d)) != 0){   //readdir 读取其中一个目录
 if(strcmp(e->d_name, ".") == 0 || strcmp(e->d_name, "..") == 0){  //比较当前目录 或者是上一级目录
  continue;   //跳回while
}
 if(n >= max){
 break;
}
    strcpy(name[n], e->d_name); //复制地址
 n= n+1;
}
closedir(d);
return n;
}