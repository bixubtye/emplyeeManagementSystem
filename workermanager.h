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
	//添加如文件
	void addfile();
	//获取文件中记录的人数
	int  getnum();
	//初始化数组
	void initemp();
	//显示职工
	void showworker();
	//判断职工是否存在
	int isiexist(int id);
	//删除职工
	void deleteemp();
	//修改职工
	void modemp();
	//查找职工
	void findemp();
	//排序职工
	void sortemp();
	//清空员工
	void clearemp();
};
