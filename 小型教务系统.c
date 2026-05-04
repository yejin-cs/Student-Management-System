#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<windows.h>

typedef struct crs
{
    char name[20];//课程名
    double score;//分数
}course;


typedef struct stu
{
    char id[15];//学号
    char name[20];//姓名
    course crs[3];//课程
    struct stu* next;//指针域
}Student;

Student* head;//全局头指针
Student* tail;//全局尾指针

//函数声明
int read_int(int *out);
int display_width(const char* s);
void print_padded(const char* s,int width);
int find_course_index(char* course_name);
int modify_student(Student* stu);
void pause_console();
void print_all();
void print_student_detail(Student* s);
void print_table_header(Student* ref);
void print_student_row(Student* s);

//计算字符串的显示宽度（中文字符占2列，ASCII占1列）
int display_width(const char* s)
{
    int w=0;
    while(*s)
    {
        unsigned char c=(unsigned char)*s;
        if(c<=0x7F){w++;s++;}
        else if((c&0xE0)==0xC0){w+=2;s+=2;}
        else if((c&0xF0)==0xE0){w+=2;s+=3;}
        else if((c&0xF8)==0xF0){w+=2;s+=4;}
        else{w++;s++;}
    }
    return w;
}

//按显示宽度左对齐输出字符串，不足部分用空格填充
void print_padded(const char* s,int width)
{
    int w=display_width(s);
    printf("%s",s);
    for(int i=w;i<width;i++) printf(" ");
}

int read_int(int *out)
{
    if(scanf("%d",out)!=1)
    {
        int c;
        while((c=getchar())!='\n'&&c!=EOF);
        return 0;
    }
    return 1;
}

void pause_console()
{
    int c;
    while((c=getchar())!='\n'&&c!=EOF);
    printf("按回车键继续...");
    getchar();
}

//从链表中查找课程名对应的crs[]下标
int find_course_index(char* course_name)
{
    if(!head||!head->next) return -1;
    Student* cur=head->next;
    while(cur)
    {
        for(int i=0;i<3;i++)
        {
            if(strcmp(course_name,cur->crs[i].name)==0)
                return i;
        }
        cur=cur->next;
    }
    return -1;
}

//修改学生信息的公共逻辑
int modify_student(Student* stu)
{
    printf("0.修改学号\n");
    printf("1.修改姓名\n");
    printf("2.修改%s成绩\n",stu->crs[0].name);
    printf("3.修改%s成绩\n",stu->crs[1].name);
    printf("4.修改%s成绩\n",stu->crs[2].name);
    int choice;
    scanf("%d",&choice);
    if(choice==0)
    {
        printf("请输入新学号: ");
        scanf("%14s",stu->id);
    }
    else if(choice==1)
    {
        printf("请输入新姓名: ");
        scanf("%19s",stu->name);
    }
    else if(choice>=2&&choice<=4)
    {
        printf("请输入新成绩: ");
        scanf("%lf",&stu->crs[choice-2].score);
    }
    else
    {
        printf("输入无效\n");
        return 0;
    }
    return 1;
}

//初始化链表
int initlist()
{
    Student* p=malloc(sizeof(Student));
    if(!p) return 0;
    p->next=NULL;
    head=p;
    tail=p;
    return 1;
}



//从文件读入数据
int loadFile()
{
    FILE* fp=fopen("students.txt","r");
    if(!fp) return 0;

    Student s;
    while(fscanf(fp,"%s %s %s %lf %s %lf %s %lf",s.id,s.name,s.crs[0].name,&s.crs[0].score,s.crs[1].name,&s.crs[1].score,s.crs[2].name,&s.crs[2].score)==8)
    {
        Student* newnode=(Student*)malloc(sizeof(Student));
        if(!newnode) break;
        *newnode=s;//结构体整体赋值
        newnode->next=NULL;

        tail->next=newnode;
        tail=newnode;
    }
    fclose(fp);
    return 1;
}



//保存数据至文件
int saveFile()
{
    FILE* fp=fopen("students.txt","w");
    if(!fp) return 0;
    Student* tmp=head->next;
    while(tmp)
    {
        fprintf(fp,"%s %s %s %lf %s %lf %s %lf\n",tmp->id,tmp->name,tmp->crs[0].name,tmp->crs[0].score,tmp->crs[1].name,tmp->crs[1].score,tmp->crs[2].name,tmp->crs[2].score);
        tmp=tmp->next;
    }
    fclose(fp);
    return 1;
}



//根据姓名查找
Student* search_name(char* name)
{
    if(!head||!head->next) return NULL;
    Student* tmp=head->next;
    while(tmp)
    {
        if(strcmp(name,tmp->name)==0) return tmp;
        tmp=tmp->next;
    }
    return NULL;
}



//根据id查找
Student* search_id(char* id)
{
    if(!head||!head->next) return NULL;
    Student* tmp=head->next;
    while(tmp)
    {
        if(strcmp(id,tmp->id)==0) return tmp;
        tmp=tmp->next;
    }
    return NULL;
}



//增加学生信息
int addinf()
{
    Student s;
    printf("请输入学号: ");
    scanf("%14s",s.id);
    if(search_id(s.id))
    {
        printf("学号已存在！\n");
        return 0;
    }
    printf("请输入姓名: ");
    scanf("%19s",s.name);
    for(int i=0;i<3;i++)
    {
        printf("请输入第%d门课程名: ",i+1);
        scanf("%19s",s.crs[i].name);
        printf("请输入%s成绩: ",s.crs[i].name);
        scanf("%lf",&s.crs[i].score);
    }

    Student* tmp=(Student*)malloc(sizeof(Student));
    if(!tmp) return 0;
    *tmp=s;//结构体整体赋值
    tmp->next=NULL;
    tail->next=tmp;
    tail=tmp;
    return 1;
}



//根据姓名删除
int del_name()
{
    char name[20];
    printf("请输入要删除的学生姓名: ");
    scanf("%19s",name);

    Student* tmp=head->next;
    Student* pre=head;
    while(tmp)
    {
        if(strcmp(tmp->name,name)==0) break;
        pre=tmp;
        tmp=tmp->next;
    }
    if(!tmp) return 0;
    if(tmp==tail)tail=pre;//如果删除的是最后一个节点，则移动尾指针
    pre->next=tmp->next;//删除节点
    free(tmp);
    return 1;
}



//根据学号删除
int del_id()
{
    char id[15];
    printf("请输入要删除的学生学号: ");
    scanf("%14s",id);

    Student* tmp=head->next;
    Student* pre=head;
    while(tmp)
    {
        if(strcmp(tmp->id,id)==0) break;
        pre=tmp;
        tmp=tmp->next;
    }
    if(!tmp) return 0;
    if(tmp==tail)tail=pre;//如果删除的是最后一个节点，则移动尾指针
    pre->next=tmp->next;//删除节点
    free(tmp);
    return 1;
}



//根据姓名修改
int modify_name()
{
    char name[20];
    printf("请输入要修改的学生姓名: ");
    scanf("%19s",name);
    Student* tmp=search_name(name);
    if(!tmp) return 0;
    return modify_student(tmp);
}



//根据id修改
int modify_id()
{
    char id[15];
    printf("请输入要修改的学生学号: ");
    scanf("%14s",id);
    Student* tmp=search_id(id);
    if(!tmp) return 0;
    return modify_student(tmp);
}



//统计分数段内学生的情况
void check_score()
{
    char course_name[20];
    printf("请输入课程名: ");
    scanf("%19s",course_name);
    double left,right;
    printf("请输入分数段下限: ");
    scanf("%lf",&left);
    printf("请输入分数段上限: ");
    scanf("%lf",&right);

    if(!head||!head->next) return;

    int n=find_course_index(course_name);
    if(n==-1)
    {
        printf("未找到课程: %s\n",course_name);
        return;
    }

    double sum=0,min=101,max=-1;
    int count=0;
    Student* tmp=head->next;

    //先打印表头，再遍历输出符合条件的学生
    print_table_header(head->next);
    while(tmp)
    {
        double score=tmp->crs[n].score;
        if(score>=left&&score<=right)
        {
            print_student_row(tmp);
            sum+=score;
            if(score<min)min=score;
            if(score>max)max=score;
            count++;
        }
        tmp=tmp->next;
    }
    printf("╚══════════════╩════════════╩══════════╩══════════╩══════════╩══════════╝\n");

    if(count==0)
    {
        printf("该分数段内没有学生\n");
        return;
    }
    printf("分数段[%.0f,%.0f]内共%d人\n",left,right,count);
    printf("总分: %.2f\n",sum);
    printf("平均分: %.2f\n",sum/count);
    printf("最低分: %.2f\n",min);
    printf("最高分: %.2f\n",max);
}



//冒泡排序实现升序
void up_sort(int key)
{
    Student* rear=NULL;//当前已经排好序的节点的起始位置
    int swapped;//剪枝标记
    do
    {
        swapped=0;
        Student* cur=head->next;
        Student* pre=head;
        while(cur->next!=rear)
        {
            Student* nxt=cur->next;
            if(cur->crs[key].score>nxt->crs[key].score)//如果顺序不对就交换节点
            {
                pre->next=nxt;
                cur->next=nxt->next;
                nxt->next=cur;
                pre=nxt;
                swapped=1;
            }
            else
            {
                pre=cur;
                cur=cur->next;
            }
        }
        rear=cur;
    } while (swapped);//如果一轮下来都没有交换，说明链表有序
}



//归并排序实现降序
Student* down_sort(Student* tmphead,int key)
{
    if(!tmphead||!tmphead->next) return tmphead;

    //找到中部节点
    Student* slow=tmphead;
    Student* fast=tmphead->next;
    while(fast->next&&fast->next->next)
    {
        slow=slow->next;
        fast=fast->next->next;
    }

    //断裂链表、递归
    Student* mid=slow->next;
    slow->next=NULL;
    tmphead=down_sort(tmphead,key);mid=down_sort(mid,key);

    Student dummy;//创建哑头节点简化操作
    Student* rear=&dummy;
    //合并链表
    while(tmphead&&mid)
    {
        if(tmphead->crs[key].score>=mid->crs[key].score)
        {
            rear->next=tmphead;
            tmphead=tmphead->next;
        }
        else
        {
            rear->next=mid;
            mid=mid->next;
        }
        rear=rear->next;
    }
    rear->next=tmphead?tmphead:mid;
    return dummy.next;
}



//排序成绩
void sort_by_course()
{
    char course_name[20];
    printf("请输入要排序的课程名: ");
    scanf("%19s",course_name);
    printf("排序方式 (0=升序/冒泡  1=降序/归并): ");
    int op;
    scanf("%d",&op);

    int n=find_course_index(course_name);
    if(n==-1)
    {
        printf("未找到课程: %s\n",course_name);
        return;
    }

    if(op==0)
    {
        up_sort(n);
    }
    else if(op==1)
    {
        head->next=down_sort(head->next,n);
    }
    //排序后重新定位尾指针
    tail=head;
    while(tail->next)tail=tail->next;
}



//打印表格表头，课程名取自ref节点
void print_table_header(Student* ref)
{
    printf("╔══════════════╦════════════╦══════════╦══════════╦══════════╦══════════╗\n");
    printf("║ ");print_padded("学号",12);
    printf(" ║ ");print_padded("姓名",10);
    printf(" ║ ");print_padded(ref->crs[0].name,8);
    printf(" ║ ");print_padded(ref->crs[1].name,8);
    printf(" ║ ");print_padded(ref->crs[2].name,8);
    printf(" ║ ");print_padded("总分",8);
    printf(" ║\n");
    printf("╠══════════════╬════════════╬══════════╬══════════╬══════════╬══════════╣\n");
}

//打印单行学生数据
void print_student_row(Student* s)
{
    double total=s->crs[0].score+s->crs[1].score+s->crs[2].score;
    printf("║ ");print_padded(s->id,12);
    printf(" ║ ");print_padded(s->name,10);
    printf(" ║ %8.2f ║ %8.2f ║ %8.2f ║ %8.2f ║\n",
        s->crs[0].score,s->crs[1].score,s->crs[2].score,total);
}

//打印所有学生
void print_all()
{
    if(!head||!head->next)
    {
        printf("暂无学生数据\n");
        return;
    }
    print_table_header(head->next);
    Student* tmp=head->next;
    while(tmp)
    {
        print_student_row(tmp);
        tmp=tmp->next;
    }
    printf("╚══════════════╩════════════╩══════════╩══════════╩══════════╩══════════╝\n");
}

//打印单个学生详情
void print_student_detail(Student* s)
{
    double total=s->crs[0].score+s->crs[1].score+s->crs[2].score;
    printf("╔══════════════════════════════╗\n");
    printf("║       学生信息详情           ║\n");
    printf("╠══════════════════════════════╣\n");
    printf("║ 学号: ");print_padded(s->id,22);printf(" ║\n");
    printf("║ 姓名: ");print_padded(s->name,22);printf(" ║\n");
    for(int i=0;i<3;i++)
    {
        printf("║ ");print_padded(s->crs[i].name,6);
        printf(": %-20.2f ║\n",s->crs[i].score);
    }
    printf("║ 总分  : %-20.2f ║\n",total);
    printf("╚══════════════════════════════╝\n");
}



//信息维护子菜单
void maintenance_menu()
{
    int choice;
    do
    {
        system("cls");
        printf("╔══════════════════════════════╗\n");
        printf("║         信息维护             ║\n");
        printf("╠══════════════════════════════╣\n");
        printf("║  [1] 增加学生信息            ║\n");
        printf("║  [2] 按姓名删除              ║\n");
        printf("║  [3] 按学号删除              ║\n");
        printf("║  [4] 按姓名修改              ║\n");
        printf("║  [5] 按学号修改              ║\n");
        printf("║  [6] 显示所有学生            ║\n");
        printf("║  [0] 返回主菜单              ║\n");
        printf("╚══════════════════════════════╝\n");
        printf("请输入选项: ");
        if(!read_int(&choice)) choice=-1;

        int ret=0;
        if(choice==1)
        {
            ret=addinf();
            if(ret) printf("添加成功！\n");
        }
        else if(choice==2)
        {
            ret=del_name();
            if(ret) printf("删除成功！\n");
            else printf("未找到该学生！\n");
        }
        else if(choice==3)
        {
            ret=del_id();
            if(ret) printf("删除成功！\n");
            else printf("未找到该学生！\n");
        }
        else if(choice==4)
        {
            ret=modify_name();
            if(ret) printf("修改成功！\n");
            else printf("操作失败！\n");
        }
        else if(choice==5)
        {
            ret=modify_id();
            if(ret) printf("修改成功！\n");
            else printf("操作失败！\n");
        }
        else if(choice==6)
        {
            print_all();
        }
        if(choice!=0) pause_console();
    } while(choice!=0);
}



//信息查询子菜单
void query_menu()
{
    int choice;
    do
    {
        system("cls");
        printf("╔══════════════════════════════╗\n");
        printf("║         信息查询             ║\n");
        printf("╠══════════════════════════════╣\n");
        printf("║  [1] 按姓名查询              ║\n");
        printf("║  [2] 按学号查询              ║\n");
        printf("║  [0] 返回主菜单              ║\n");
        printf("╚══════════════════════════════╝\n");
        printf("请输入选项: ");
        if(!read_int(&choice)) choice=-1;

        if(choice==1)
        {
            char name[20];
            printf("请输入姓名: ");
            scanf("%19s",name);
            Student* s=search_name(name);
            if(s) print_student_detail(s);
            else printf("未找到该学生！\n");
            pause_console();
        }
        else if(choice==2)
        {
            char id[15];
            printf("请输入学号: ");
            scanf("%14s",id);
            Student* s=search_id(id);
            if(s) print_student_detail(s);
            else printf("未找到该学生！\n");
            pause_console();
        }
    } while(choice!=0);
}



//排序子菜单
void sort_menu()
{
    int choice;
    do
    {
        system("cls");
        printf("╔══════════════════════════════╗\n");
        printf("║           排序               ║\n");
        printf("╠══════════════════════════════╣\n");
        printf("║  [1] 按课程排序              ║\n");
        printf("║  [0] 返回主菜单              ║\n");
        printf("╚══════════════════════════════╝\n");
        printf("请输入选项: ");
        if(!read_int(&choice)) choice=-1;

        if(choice==1)
        {
            if(!head||!head->next)
            {
                printf("暂无学生数据\n");
            }
            else
            {
                sort_by_course();
                printf("排序完成，结果如下：\n");
                print_all();
            }
            pause_console();
        }
    } while(choice!=0);
}



int main()
{
    SetConsoleOutputCP(65001);

    if(!initlist())
    {
        printf("内存初始化失败\n");
        return 1;
    }
    loadFile();

    int choice;
    do
    {
        system("cls");
        printf("╔══════════════════════════════╗\n");
        printf("║     小型教务管理系统         ║\n");
        printf("╠══════════════════════════════╣\n");
        printf("║  [1] 信息维护                ║\n");
        printf("║  [2] 信息查询                ║\n");
        printf("║  [3] 成绩统计                ║\n");
        printf("║  [4] 排序                    ║\n");
        printf("║  [0] 保存并退出              ║\n");
        printf("╚══════════════════════════════╝\n");
        printf("请输入选项: ");
        if(!read_int(&choice)) choice=-1;

        if(choice==1) maintenance_menu();
        else if(choice==2) query_menu();
        else if(choice==3)
        {
            system("cls");
            printf("╔══════════════════════════════╗\n");
            printf("║         成绩统计             ║\n");
            printf("╚══════════════════════════════╝\n");
            check_score();
            pause_console();
        }
        else if(choice==4) sort_menu();
    } while(choice!=0);

    saveFile();

    //释放链表内存
    Student* tmp=head;
    while(tmp)
    {
        Student* next=tmp->next;
        free(tmp);
        tmp=next;
    }

    printf("数据已保存，再见！\n");
    return 0;
}
