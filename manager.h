#pragma once  
#include<iostream>  
#include<string> 
#include"worker.h"
class manager :public worker
{
public:
	//构造函数
	manager(int id, int depid, std::string name);
	//显示员工基本信息
	virtual void showperon();
	//得到员工职务
	virtual std::string getjob();
};

