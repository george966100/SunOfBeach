#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <string.h>

char *load(char *path);//char只能放一个字符，c语言不能返回数组，所以只能使用指针来得到地址
int list(char* dir,char name[][200],int max);

int main(){

char path[500];
char name[100][200];
printf("Please enter the path.\n");
scanf("%s",path);//得到文件地址

int count = list(path, name, 500);//调用list函数  会接收来自list函数的返回值
printf("collected %d names\n", count);
for(int i = 0; i < count; i++){   //打印出所有单词，count
printf("%s\n", name[i]);
}

char *File = load(path);  //调用函数，之后会返回一个File的值
if(File == 0){   //防止文件不存在
    printf("error.\n");
    return 1;
}
printf("%s",File);
free(File);      //释放内存
    return 0;
}

char *load(char *path){   //自定义函数主体（load） 将文件存入内存
    //在这个函数中有file和File两个不同的指针变量，file指向的是真正文件的地址
    //                                         File指向的是内存的地址
    FILE *file = fopen(path,"r");  //file open，r：只读取
  if(file == 0){     //防止文件不存在
        return 0;
    }
char *File = malloc(100000);//开辟了一个10万格的地址，File的指针指向这个地方
  if(File ==0){
        fclose(file);   //释放内存
        return 0;
    }
long Store = fread(File,1,100000,file);  //将文件内容存入开辟的内存
  File[Store]=0;    //将文件封口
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