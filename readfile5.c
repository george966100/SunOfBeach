#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <string.h>

char *load(char *path);//char只能放一个字符，c语言不能返回数组，所以只能使用指针来得到地址
int list(char* dir,char name[][200],int max);

int main(){

char dir[500];
char name[100][200];
printf("Please enter the folder path.\n");
scanf("%499s",dir);//得到文件夹地址

int count = list(dir, name, 100);//调用list函数  会接收来自list函数的返回值
if(count == 0){//文件夹打不开或者里面没有文件
    printf("no files found\n");
    return 1;
}
printf("found %d files\n\n", count);

long totalBytes = 0;//总共读了多少字节
int ok = 0;//成功读了几篇

for(int i = 0; i < count; i++){
char full[800];
sprintf(full, "%s\\%s", dir, name[i]);//拼路径：文件夹 + \ + 文件名

char *File = load(full);//调用load，读第 i 篇
if(File == 0){//防止文件读不出来
    printf("%s  read failed\n", name[i]);
    continue;//这一篇跳过，读下一篇
}
long len = strlen(File);//这篇文档有多长
totalBytes = totalBytes + len;
ok = ok + 1;
printf("%s  %ld bytes\n", name[i], len);
free(File);//用完就还
}

printf("\n----\n");
printf("loaded %d / %d documents\n", ok, count);
printf("total  %ld bytes\n", totalBytes);

    return 0;
}


char *load(char *path){   //自定义函数主体（load） 将文件存入内存
    //在这个函数中有file和File两个不同的指针变量，file指向的是真正文件的地址
    //                                         File指向的是内存的地址
    FILE *file = fopen(path,"r");  //file open，r：只读取
  if(file == 0){     //防止文件不存在
        return 0;
    }
char *File = malloc(100000 + 1);//开辟了10万格，多留1格给'\0'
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