#include"workermanager.h"
#include"emploree.h"
#include"manager.h"
#include"boss.h"
#include<vector>
#include<string>
int  workermanager::getnum()
{
	std:: ifstream ifs;
	ifs.open(FILENAME);
	int id;
	std::string name;
	int depid;
	int num=0;
	while (ifs >> id && ifs >> name && ifs >> depid)
	{
		num++;
	}
	return num;
}
workermanager::workermanager()
{
	std::ifstream ifs;
	ifs.open(FILENAME);
	//文件不存在
	if (!ifs.is_open())
	{
		m_empnum = 0;
		m_emparry = {};
		fileisempty = true;
		ifs.close();
		return;
	}
	char ch;
	ifs >> ch;
	//文件存在但是为空
	if (ifs.eof())
	{
		m_empnum = 0;
		m_emparry = {};
		fileisempty = true;
		ifs.close();
		return;
	}
	//文件不为空
	int num = getnum();
	m_empnum = num;
}
workermanager::~workermanager()
{
	for(worker*worker:m_emparry)
	{
		delete worker;
	}
}
void workermanager::addfile()
{
	std::ofstream ofs;
	ofs.open(FILENAME);
	for (int i = 0; i < m_empnum; i++)
	{
		ofs << m_emparry[i]->m_id << " "
			<< m_emparry[i]->m_name << " "
			<< m_emparry[i]->m_depid << std::endl;
	}
	ofs.close();
}
void workermanager::showmanu()
{
	std::cout << "**************************************" << std::endl;
	std::cout << "***************欢迎使用职工管理系统！***" << std::endl;
	std::cout << "0退出" << std::endl;
	std::cout << "1增加职工" << std::endl;
	std::cout << "2显示职工" << std::endl;
	std::cout << "3删除职工" << std::endl;
	std::cout << "4修改职工" << std::endl;
	std::cout << "5查找" << std::endl;
	std::cout << "6排序" << std::endl;
	std::cout << "7清空" << std::endl;
}
void workermanager::exitsystem()
{
	std::cout << "欢迎下次使用！" << std::endl;
	system("pause");
	exit(0);
}
void workermanager::addnewworker()
{
	std::cout << "请输入你想添加的总人数：" << std::endl;
	int newnum;
	std::cin >> newnum;
	if (newnum > 0)
	{
		std::vector<worker*> newemp;
		if (m_empnum > 0)
		{
			for (int i = 0; i < m_empnum; i++)
			{
				newemp.push_back(m_emparry[i]);
			}
		}
		//添加职工
		std::string name;
		int id;
		int depid;
		for (int i = 0; i < newnum; i++)
		{
			std::cout << "请输入你要添加的第" << i + 1 << "位职工的信息" << std::endl;
			std::cout << "先输入职工编号：" << std::endl;
			std:: cin >> id;
			std::cout << "部门编号：" << std::endl;
			std::cin >> depid;
			std::cout << "姓名：" << std::endl;
			std::cin >> name;
			worker* worker = NULL;
			switch (depid)
			{
			case 1:
				worker = new employee(id, depid, name);
				break;
			case 2:
				worker = new manager(id, depid, name);
				break;
			case 3:
				worker = new boss(id, depid, name);
				break;
			default:
				break;
			}
			m_emparry.push_back(worker);
		}
		m_empnum = m_empnum + newnum;
		//更新标志职工为空的信号
		fileisempty = false;
		std::cout << "成功添加！" << std::endl;
		addfile();
	}
	else
	{
		std::cout << "输入数据有误！" << std::endl;
	}
	system("pause");
	system("cls");
}