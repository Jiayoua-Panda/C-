#ifdef _MSC_VER
#pragma execution_character_set("utf-8")
#endif
#include<iostream>
#include<fstream>
#include<iomanip>
#include<cstring>
#include<cstdlib>
#include<cctype>
#include<limits>
#ifdef _WIN32
#include<windows.h>
#define PAUSE() system("pause")
#define CLEAR() system("cls")
#else
#include<termios.h>
#include<unistd.h>
void pause_impl();  // 前向声明，定义在 using namespace std 之后
#define PAUSE() pause_impl()
#define CLEAR() system("clear")
#endif
using namespace std;

#ifndef _WIN32
void pause_impl() {
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    tcflush(STDIN_FILENO, TCIFLUSH);   // 清内核输入队列（含残留 \n）
    cout << "按回车键继续..." << flush;
    char c;
    read(STDIN_FILENO, &c, 1);         // 直接读1个字节，不经过 cin 缓冲
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    cout << "\n";
}
#endif

#define M 16
#define N 14
#define K 3

class student	//类的定义，包括学生信息
{	char name[M];
	char num[N];
	int score[K];
	double gpa[K];
	double agpa;
public:
	student(){}
	char *getnum() {return num;}  //获取学号
	char *getname() {return name;}  //获取姓名
	void setnum(char nu[]);   //设置学号
	void setname(char na[]);  //设置姓名
	void setscore(int sc[]);  //设置学生成绩
	void setgpa(double g[]);  //设置学生成绩相应绩点
	void setagpa(double ag);  //设置学生的平均绩点
	void computegpa();        //求学生成绩相应绩点
	void computeagpa();       //求学生的平均绩点
	void getscore(int sc[]);  //取出学生成绩
	void getgpa(double g[]);  //取出学生绩点
	void getagpa(double &ag); //取得学生的平均绩点
	void disp();              //输出学生信息
};

void student::setnum(char nu[])
{	strcpy(num,nu);}
void student::setname(char na[])
{	strcpy(name,na);}
void student::setscore(int sc[])
{	for(int i=0;i<K;i++)
	score[i]=sc[i];
}
void student::setgpa(double g[])
{	for(int i=0;i<K;i++)
	gpa[i]=g[i];
}
void student::setagpa(double ag)
{	agpa=ag;}
void student::computegpa()
{	for(int i=0;i<K;i++)
		if(score[i]>=60) gpa[i]=(score[i]-50)/10+(score[i]%10)*0.1;
		else gpa[i]=0.0;
}
void student::computeagpa()
{	double s=0;
	int j;
	for(int i=0;i<K;i++) s+=gpa[i];
	s/=K;
	j=int(s*10+0.5);
	agpa=j/10+(j%10)*0.1;
}
void student::getscore(int sc[])
{	for(int i=0;i<K;i++)
	sc[i]=score[i];
}
void student::getgpa(double g[])
{	for(int i=0;i<K;i++)
	g[i]=gpa[i];
}
void student::getagpa(double &ag)
{	ag=agpa;}
void student::disp()
{	cout<<setw(12)<<num<<setw(12)<<name;
	for(int i=0;i<K;i++)
	cout<<setw(8)<<score[i];
	for(int i=0;i<K;i++)  // 修复：重新声明 i
	cout<<setw(8)<<gpa[i];
	cout<<setw(8)<<agpa<<endl;
}

class userdatabase
{	int nelem;    //学生信息表中的元素个数
	int maxu;     //最多的学生
	student *user;//指向学生信息的指针
public:
	userdatabase(int n=30);//构造函数,初始化学生信息表,将user.txt读到user[]中
	~userdatabase();       //析构函数,将user[]写入user.txt文件中
	void clear();          //删除所有学生的信息
	void add_record(char *nu,char *na,int sc[]);//添加学生信息,插入学生后仍按升序排列
	void delete_record(student *p,int *k);      //删除学生信息
	void modify_record(student *p,int sc[]);    //修改学生信息
	student *query(char *nu,int *k);//按学号查找 顺序查找,这里也可以用折半查找
	void sorta_num();  //按学号升序排序 选择排序法
	void sorta_name(); //按姓名升序排序 插入排序法
	void sorta_agpa(); //按平均绩点升序排序 冒泡排序法
	void sort_num();   //按学号降序排序 选择排序法
	void sort_name();  //按姓名降序排序,将排成升序的对象数组逆向放置
	void sort_agpa();  //按平均绩点降序排序 冒泡排序法
	void disp();       //输出所有学生信息
};

userdatabase::userdatabase(int n)
{	int i,sc[K];
	double g[K],ag;
	char num[N],na[M];
	ifstream infile;
	infile.open("user.txt",ios::in);  // 修复：去掉非标准的 ios::nocreate
	if(!infile)
	{	cout<<"--------------------------------------------------------------------------------"<<endl;
		cout<<"                                打开文件错误!\n";
		cout<<"--------------------------------------------------------------------------------"<<endl;
		exit(0);
	}
	nelem=0;
	maxu=n;
	if(n)
		user=new student[n];
	else
		user=0;
	while(infile>>num)
	{	infile>>na;
		for(i=0;i<K;i++)
			infile>>sc[i];
		for(i=0;i<K;i++)
			infile>>g[i];
		infile>>ag;
		if(nelem==maxu)
		{	student *newp;
			newp=new student[maxu+10];
			for(i=0;i<nelem;i++)
				newp[i]=user[i];
			delete[] user;  // 修复：标准 delete[]
			maxu+=10;
			user=newp;
		}
		user[nelem].setnum(num);
		user[nelem].setname(na);
		user[nelem].setscore(sc);
		user[nelem].setgpa(g);
		user[nelem].setagpa(ag);
		nelem++;
	}
	infile.close();
}

userdatabase::~userdatabase()
{	int sc[K];
	double g[K],ag;
	ofstream out;
	out.open("user.txt",ios::out);
	for(int i=0;i<nelem;i++)
	{	out<<setw(12)<<user[i].getnum()<<setw(12)<<user[i].getname();
		user[i].getscore(sc);
		user[i].getgpa(g);
		user[i].getagpa(ag);
		for(int j=0;j<K;j++) out<<setw(8)<<sc[j];
		for(int j=0;j<K;j++) out<<setw(8)<<g[j];  // 修复：重新声明 j
		out<<setw(8)<<ag<<endl;
	}
	out.close();
	delete[] user;  // 修复：标准 delete[]
	nelem=0;
}

void userdatabase::sorta_num()
{	int i,j,p;
	student s;
	for(i=0;i<nelem-1;i++)
	{	p=i;
		for(j=i+1;j<nelem;j++)
			if(strcmp(user[j].getnum(),user[p].getnum())<0) p=j;  // 修复：<0 替代 ==-1
		if(p!=i)
		{s=user[p];user[p]=user[i];user[i]=s;}
	}
}
void userdatabase::sorta_name()
{	int i,j;
	student s;
	for(i=1;i<nelem;i++)
	{	s=user[i];
		for(j=i-1;j>=0&&(strcmp(s.getname(),user[j].getname())<0);j--)  // 修复：<0
			user[j+1]=user[j];
		user[j+1]=s;
	}
}
void userdatabase::sorta_agpa()
{	int i,j;
	student s;
	double ag1,ag2;
	for(i=0;i<nelem-1;i++)
		for(j=0;j<nelem-1-i;j++)
		{	user[j].getagpa(ag1);user[j+1].getagpa(ag2);
			if(ag1>ag2)
			{s=user[j];user[j]=user[j+1];user[j+1]=s;}
		}
}
void userdatabase::sort_num()
{	int i,j,p;
	student s;
	for(i=0;i<nelem-1;i++)
	{	p=i;
		for(j=i+1;j<nelem;j++)
			if(strcmp(user[j].getnum(),user[p].getnum())>0) p=j;  // 修复：>0 替代 ==1
		if(p!=i)
		{s=user[p];user[p]=user[i];user[i]=s;}
	}
}
void userdatabase::sort_name()
{	int i;
	student s;
	sorta_name();
	for(i=0;i<nelem/2;i++)
	{	s=user[i];
		user[i]=user[nelem-1-i];
		user[nelem-1-i]=s;
	}
}
void userdatabase::sort_agpa()
{	int i,j;
	student s;
	double ag1,ag2;
	for(i=0;i<nelem-1;i++)
		for(j=0;j<nelem-1-i;j++)
		{	user[j].getagpa(ag1);user[j+1].getagpa(ag2);
			if(ag1<ag2)
			{s=user[j];user[j]=user[j+1];user[j+1]=s;}
		}
}
void userdatabase::add_record(char *nu,char *na,int sc[])
{	if(nelem==maxu)
		{	student *newp;
			newp=new student[maxu+10];
			for(int i=0;i<nelem;i++)
				newp[i]=user[i];
			delete[] user;  // 修复：标准 delete[]
			maxu+=10;
			user=newp;
		}
	user[nelem].setnum(nu);
	user[nelem].setname(na);
	user[nelem].setscore(sc);
	user[nelem].computegpa();
	user[nelem].computeagpa();
	nelem++;
	sorta_num();
}

void grade_gudgement(int &sc)
{	char s1[80];
	int j;  // 修复：在循环外声明 j
	while(sc<0||sc>100)
	{	cout<<"成绩输入有误!请重新输入:"<<endl;
		cin>>s1;
		cout<<endl;
		for(j=0;s1[j];j++)
	    	while(s1[j]<'0'||s1[j]>'9')
			{	cout<<"成绩输入有误!请重新输入:"<<endl;
				cin>>s1;
				j=0;
				cout<<endl;
			}
		for(j=0,sc=0;s1[j];j++) sc=sc*10+int(s1[j]-'0');
	}
}

void userdatabase::modify_record(student *p,int sc[])
{	(*p).setscore(sc);
	(*p).computegpa();
	(*p).computeagpa();
}
void userdatabase::delete_record(student *p,int *k)
{	for(int i=*k;i<nelem;i++) user[i]=user[i+1];
	nelem--;
}
student* userdatabase::query(char *nu,int *k)
{	for(int i=0;i<nelem;i++)
	{	if(strcmp(nu,user[i].getnum())==0)
		{	*k=i;
			return(&user[i]);
		}
	}
	return NULL;
}
void userdatabase::disp()
{	int i=0;
	if(nelem>0)
	{	cout<<setw(12)<<"学号"<<setw(12)<<"姓名"<<setw(8)<<"高数"<<setw(8)<<"物理"<<setw(8)<<"程序设计"<<setw(8)<<"绩点1"<<setw(8)<<"绩点2"<<setw(8)<<"绩点3"<<setw(8)<<"平均绩点"<<endl;
		for(;i<nelem;i++)
		{	user[i].disp();
			if((i+1)%10==0)
			{	PAUSE();
				CLEAR();
				cout<<setw(12)<<"学号"<<setw(12)<<"姓名"<<setw(8)<<"高数"<<setw(8)<<"物理"<<setw(8)<<"程序设计"<<setw(8)<<"绩点1"<<setw(8)<<"绩点2"<<setw(8)<<"绩点3"<<setw(8)<<"平均绩点"<<endl;
			}
		}
	}
	else cout<<"                                  没有学生信息!"<<endl;
}
void userdatabase::clear()
{	char s1[80];
	cout<<"请确认要删除全部记录!<Y/N>\n";
	cin>>s1;
	while(strlen(s1)!=1||s1[0]!='Y'&&s1[0]!='y'&&s1[0]!='N'&&s1[0]!='n')
	{	cout<<"输入有误，请重新选择:";
		cin>>s1;
	}
	if(s1[0]=='Y'||s1[0]=='y')
	{	nelem=0;
		cout<<"                               已全部删除!\n";
	}
	else if(s1[0]=='N'||s1[0]=='n') cout<<"                              已放弃删除!\n";
}

int menu_select()
{	char*m[8]={"1 - 增加记录","2 - 修改记录","3 - 删除记录","4 - 查找","5 - 排序","6 - 显示记录","7 - 全删","0 - 退出"};
	int i;
	char choice[80];
	do{		CLEAR();
			cout<<"\t\t 请选择以下功能"<<endl;
			for(i=0;i<8;i++) cout<<"\t\t  "<<m[i]<<endl;
			cout<<"\t\t输入选择：";
			cin>>choice;
			if (choice[0]<'0'||choice[0]>'7'||choice[1]!='\0') cout<<endl<<"输入非法,请输入0~7:"<<endl;
			PAUSE();
    }while(choice[0]<'0'||choice[0]>'7'||choice[1]!='\0');
	return(choice[0]-'0');
}
void menu_print()
{	cout<<"       ----------------------------------------------"<<endl;
	cout<<"                  欢迎进入学生成绩管理系统           "<<endl;
	cout<<"       ----------------------------------------------"<<endl;
	PAUSE();
}
void panduan(char nu[80])
{
	userdatabase grade;
	student *stud;
	int k;
	if(grade.query(nu,&k))
	{	cout<<"该学生已存在!"<<endl;
		stud=grade.query(nu,&k);
		(*stud).disp();
	}
	else
	{	for(int i=0;nu[i];i++)
		while(nu[i]<'0'||nu[i]>'9')
		{	i=0;
		  	cout<<"学号输入有误!请重新输入:";
			cin>>nu;
			cout<<endl;
			panduan(nu);
		}
	}
}

int main()  // 修复：void main -> int main
{
#ifdef _WIN32
	SetConsoleOutputCP(CP_UTF8);  // 使控制台正确输出 UTF-8 中文
	SetConsoleCP(CP_UTF8);
#endif
	char*m[7]={"1 - 按学号（升序）","2 - 按姓名（升序）","3 - 按平均绩点（升序）","4 - 按学号（降序）","5 - 按姓名（降序）",
				"6 - 按平均绩点（降序）","0 - 返回"};
	char nu[N],na[M],s1[80];
	int sc[K],i,j,k;
	menu_print();
	userdatabase grade;
	student *stud;
	for(;;)
	{	switch(menu_select())
		{
		case 1:
			CLEAR();
			cout<<"       **********************************************"<<endl;
			cout<<"                         增加记录                    "<<endl;
			cout<<"       **********************************************"<<endl;
			cout<<"请输入学生学号:";
			cin>>nu;
			cout<<endl;
			if(grade.query(nu,&k))
				{	cout<<"该学生存在!"<<endl;
					stud=grade.query(nu,&k);
					(*stud).disp();
				}
			else
				{	for(i=0;nu[i];i++)
					while(nu[i]<'0'||nu[i]>'9')
				{	i=0;
					cout<<"学号输入有误!请重新输入:";
					cin>>nu;
					cout<<endl;
					panduan(nu);
				}
			if(!grade.query(nu,&k))
			{
			cout<<"请输入学生姓名:";
			cin>>na;
			cout<<endl;
			for(i=0;na[i];i++)
				while(!isalpha(na[i]))
				{	i=0;
					cout<<"姓名输入有误!请重新输入:";
					cin>>na;
					cout<<endl;
				}
            cout<<"请输入各科成绩，按高数，物理，程序设计的顺序:"<<endl;
			cout<<endl;
			for(i=0;i<K;i++)
			{	cout<<"请输人第"<<i+1<<"门课程成绩:"<<endl;
				cin>>s1;
				cout<<endl;
				for(j=0;s1[j];j++)
					while(s1[j]<'0'||s1[j]>'9')
					{	cout<<"成绩输入有误!请重新输入:"<<endl;
						cin>>s1;
						j=0;
						cout<<endl;
					}
				for(j=0,sc[i]=0;s1[j];j++) sc[i]=sc[i]*10+int(s1[j]-'0');
				grade_gudgement(sc[i]);
			}
            grade.add_record(nu,na,sc);
			}
				}
			PAUSE();
			break;
		case 2:
		    CLEAR();
			cout<<"       **********************************************"<<endl;
			cout<<"                         修改记录                    "<<endl;
			cout<<"       **********************************************"<<endl;
			cout<<"请输入学生学号:";
			cin>>nu;
			cout<<endl;
			for(i=0;nu[i];i++)
				while(nu[i]<'0'||nu[i]>'9')
				{	i=0;
					cout<<"学号输入有误!请重新输入:";
					cin>>nu;
					cout<<endl;
				}
			if(!grade.query(nu,&k))
				{	cout<<"该学生不存在!"<<endl;
				}
				else
				{	stud=grade.query(nu,&k);
					cout<<setw(12)<<"学号"<<setw(12)<<"姓名"<<setw(8)<<"高数"<<setw(8)<<"物理"<<setw(8)<<"程序设计"<<setw(8)<<"绩点1"<<setw(8)<<"绩点2"<<setw(8)<<"绩点3"<<setw(8)<<"平均绩点"<<endl;
					(*stud).disp();
					cout<<endl;
					cout<<"请输入各科成绩，按高数，物理，程序设计的顺序:"<<endl;
					cout<<endl;
					for(i=0;i<K;i++)
					{	cout<<"请输人第"<<i+1<<"门课程成绩:"<<endl;
						cin>>s1;
						cout<<endl;
						for(j=0;s1[j];j++)
							while(s1[j]<'0'||s1[j]>'9')
							{	cout<<"成绩输入有误!请重新输入:"<<endl;
								cin>>s1;
								j=0;
								cout<<endl;
							}
						for(j=0,sc[i]=0;s1[j];j++) sc[i]=sc[i]*10+int(s1[j]-'0');
						grade_gudgement(sc[i]);
					}
					grade.modify_record(stud,sc);
				}
			PAUSE();
			break;
		case 3:
		    CLEAR();
			cout<<"       **********************************************"<<endl;
			cout<<"                         删除记录                    "<<endl;
			cout<<"       **********************************************"<<endl;
			cout<<"请输入学生学号:";
			cin>>nu;
			cout<<endl;
			for(i=0;nu[i];i++)
				while(nu[i]<'0'||nu[i]>'9')
				{	i=0;
					cout<<"学号输入有误!请重新输入:";
					cin>>nu;
					cout<<endl;
				}
				if(!grade.query(nu,&k)) cout<<"该学生不存在!"<<endl;
				else
				{	stud=grade.query(nu,&k);
					cout<<setw(12)<<"学号"<<setw(12)<<"姓名"<<setw(8)<<"高数"<<setw(8)<<"物理"<<setw(8)<<"程序设计"<<setw(8)<<"绩点1"<<setw(8)<<"绩点2"<<setw(8)<<"绩点3"<<setw(8)<<"平均绩点"<<endl;
					(*stud).disp();
					cout<<endl;
					cout<<"                          请确认要删除该学生记录!<Y/N>:     ";
					cin>>s1;
					cout<<endl;
					while(strlen(s1)!=1||s1[0]!='Y'&&s1[0]!='y'&&s1[0]!='N'&&s1[0]!='n')
					{	cout<<"输入有误，请重新选择:"<<endl;
						cin>>s1;
						cout<<endl;
					}
					if(s1[0]=='Y'||s1[0]=='y')
					{	stud=grade.query(nu,&k);
						grade.delete_record(stud,&k);
					}
				}
			PAUSE();
			break;
		case 4:
		    CLEAR();
			cout<<"       **********************************************"<<endl;
			cout<<"                         查询记录                    "<<endl;
			cout<<"       **********************************************"<<endl;
			cout<<"请输入学生学号:";
			cin>>nu;
			cout<<endl;
			for(i=0;nu[i];i++)
				while(nu[i]<'0'||nu[i]>'9')
				{	i=0;
					cout<<"学号输入有误!请重新输入:";
					cin>>nu;
					cout<<endl;
				}
			if(!grade.query(nu,&k))
				{	cout<<"该学生不存在!"<<endl;
				}
				else
				{	stud=grade.query(nu,&k);
					cout<<setw(12)<<"学号"<<setw(12)<<"姓名"<<setw(8)<<"高数"<<setw(8)<<"物理"<<setw(8)<<"程序设计"<<setw(8)<<"绩点1"<<setw(8)<<"绩点2"<<setw(8)<<"绩点3"<<setw(8)<<"平均绩点"<<endl;
					(*stud).disp();
					cout<<endl;
				}
			PAUSE();
			break;
		case 5:
		    CLEAR();
			for(i=0;i<7;i++) cout<<"\t\t  "<<m[i]<<endl;
			cout<<"\t\t请输入选择：";
			cin>>i;
			switch(i)
			{
			case 1:grade.sorta_num();
				break;
			case 2:grade.sorta_name();
				break;
			case 3:grade.sorta_agpa();
				break;
			case 4:grade.sort_num();
				break;
			case 5:grade.sort_name();
				break;
			case 6:grade.sort_agpa();
				break;
			case 0:
				break;
			}
			if(i>=1&&i<=6) {
				cout<<endl;
				grade.disp();
			}
			PAUSE();
			break;
        case 6:
		    CLEAR();
			cout<<"       **********************************************"<<endl;
			cout<<"                         显示记录                    "<<endl;
			cout<<"       **********************************************"<<endl;
			grade.disp();
			PAUSE();
			break;
		case 7:
			CLEAR();
			cout<<"           *****************************************************"<<endl;
			cout<<"                                   全删"<<endl;
			cout<<"********************************************************************************"<<endl;
			grade.clear();
			PAUSE();
			break;
		case 0:
			CLEAR();
			cout<<"Goodbye!"<<endl;
			grade.~userdatabase();
			PAUSE();
			exit(0);
		}
	}
	return 0;
}
