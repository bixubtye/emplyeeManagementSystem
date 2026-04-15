#pragma once
#include <iostream>
#include"worker.h"
#include<string>
#include<fstream>
#include<vector>
const std::string FILENAME = "worker.txt";
class workermanager
{
public:
	workermanager();
	void showmanu();
	void exitsystem();
	~workermanager();
	//记录文件中职工的个数
	int m_empnum;
	//员工数组的指针
	std::vector<worker*> m_emparry;
	//判断文件是否为空 标志
	bool fileisempty;
	void addnewworker();
	void addfile();
	//获取文件中记录的人数
	int  getnum();
};
