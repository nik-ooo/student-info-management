#include<stdio.h>
#include<stdlib.h>
struct semi
{
	int semi_id;
	char semi_name[20];
	struct grade * grade_head;
	struct semi *next;
};
struct stu
{
	int num;
	int clas;
	char stuname[20];
	struct stu *nextstu;
};
struct grade
{
	int num;
	int ch_score,ma_score,en_score,com_score;
	int sum;
	float ave;
	struct grade *next;
};
struct semi* semi_head=NULL;
struct stu * stu_head=NULL;
void insertsemi() //建立学期链表
{
	int id;
	struct semi *p;
	p=(struct semi*)malloc(sizeof(struct semi));
	if(p==NULL){
		printf("内存分配错误");
		return;
	}
	else{
		p->grade_head=NULL;
		p->next=NULL;
		printf("input semi_id");
		if (scanf("%d", &id) != 1) {
		    printf("输入错误\n");//判断是否有效输入
		    free(p);
		    return;
		}
		for (struct semi*q = semi_head; q != NULL; q = q->next)
		{
		    if (q->semi_id == id) {
		        printf("学期号重复\n");
		        free(p);
		        return;
		    }
		}
		p->semi_id=id;
		printf("input semi_name");
		if (scanf("%s",p->semi_name) != 1) {//判断是否有效输入
		    printf("输入错误\n");
		    free(p);
		    return;
		}
		if(semi_head==NULL){
			semi_head=p;
			semi_head->next=NULL;
		}
		else{
			struct semi * q=semi_head;//找链表尾
			while(q->next!=NULL)
			{
				q=q->next;
			}
			q->next=p;
			p->next=NULL;
		}
	}
}
void insert_stu()//添加学生链表
{
	struct stu * p;
	p=(struct stu*) malloc (sizeof(struct stu));
	if(p==NULL){
		printf("error");
	}
	else{
		printf("input stu num");
		if (scanf("%d",&p->num) != 1) {
		    printf("输入错误\n");
		    free(p);
		    return;
		}
		for (struct stu *q = stu_head; q != NULL; q = q->nextstu) {
		    if (q->num == p->num) {
		        printf("学生已经存在\n");
		        free(p);
		        return;
		    }
		}
		printf("input stu class");
		if (scanf("%d",&p->clas) != 1) {
		    printf("输入错误\n");
		    free(p);
		    return;
		}
		printf("input stu name");
		if (scanf("%19s",p->stuname) != 1) {
		    printf("输入错误\n");
		    free(p);
		    return;
		}
		if(stu_head==NULL){
			stu_head=p;
			stu_head->nextstu=NULL;
		}
		else{
			struct stu *q=stu_head;
			while(q->nextstu!=NULL)
			{
				q=q->nextstu;
			}
			q->nextstu=p;
			p->nextstu=NULL;
		}
	}
}
void insert_score()//添加成绩功能
{
	int wanna_semi_id,wanna_class;
	printf("input wanna_semi_id and wanna_class");
	scanf("%d %d",&wanna_semi_id,&wanna_class);
	struct semi * p=semi_head;
	while(p!=NULL && p->semi_id!=wanna_semi_id)
	{
		p=p->next;
	}
	if (p == NULL)
	{
	    printf("未找到相应学期\n");//p是学期指针
	    return;
	}
	struct grade * q,*j;
	struct stu *i=stu_head;//q是新成绩，j负责找最尾链表指针，i负责判断学生归属班级是否正确
	q=(struct grade*) malloc(sizeof(struct grade));
	if(q==NULL){
		printf("内存分配出错");
		return;
	}
	printf("input your target stu num,chinese score,math score,english score,computer score");
	scanf("%d %d %d %d %d",&q->num,&q->ch_score,&q->ma_score,&q->en_score,&q->com_score);
	q->sum=q->ch_score+q->com_score+q->en_score+q->ma_score;
	q->ave=(q->sum)/4.0;
	while(i!=NULL && i->num!=q->num)
		{
			i=i->nextstu;//遍历stu链表若不存在学生会自动轮到最后的空地址
		}
	if(i!=NULL){
		q->next=NULL;
		if(i->clas==wanna_class){
			if(p->grade_head==NULL){
				p->grade_head=q;
			}
			else{
				j=p->grade_head;
				while(j->next!=NULL)
				{
					j=j->next;
				}
				j->next=q;
				q->next=NULL;
			}
			printf("添加成绩成功");
		}
		else{
			printf("班级归属错误");
			free(q);
			return;
		}//TODO
	}
	else{
		printf("学生未找到请先建，请先建立学生档案");
		free(q);
		return ;
	}
	
}
void edit_grade()//编辑成绩功能
{
	int edit_num,edit_semi_id;
	printf("输入要改的学期号和学生学号");
	scanf("%d %d",&edit_semi_id,&edit_num);
	struct semi *s = semi_head;
	while (s != NULL && s->semi_id != edit_semi_id)
	{
	    s = s->next;
	}
	if (s == NULL)
	{
	    printf("未找到相应学期\n");
	    return;
	}
	struct grade *p = s->grade_head;
	while(p!=NULL && p->num!=edit_num)
	{
		p=p->next;
	}
	if(p==NULL)
	{
		printf("未找到目标学生");
		return;//TODO
	}
	else
	{
		printf("输入要改的语文数学英语计算机成绩");
		scanf("%d %d %d %d",&p->ch_score,&p->ma_score,&p->en_score,&p->com_score);
		p->sum=	p->ch_score+p->com_score+p->en_score+p->ma_score;
		p->ave=(p->sum)/4.0;
		printf("编辑成功");
	}
}

