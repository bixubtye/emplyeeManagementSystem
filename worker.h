#pragma once
#include<iostream>
#include<string>
class worker
{
public:
	//显示员工基本信息
	virtual void showperon() = 0;
	//得到员工职务
	virtual std::string getjob() = 0;
	int m_id;
	std::string m_name;
	int m_depid;
};
