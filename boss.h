#pragma once
#include"worker.h"
#include<iostream>
#include<string>
class boss :public worker
{
public:
	//构造函数
	boss(int id, int depid, std::string name);
	//显示员工基本信息
	virtual void showperon();
	//得到员工职务
	virtual std::string getjob();
};
