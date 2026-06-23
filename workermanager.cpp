#include"workermanager.h"
#include"emploree.h"
#include"manager.h"
#include"boss.h"
#include<vector>
#include<string>
using std::cout;
using std::endl;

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
	initemp();
}
workermanager::~workermanager()
{
	for(worker*worker:m_emparry)
	{
		delete worker;
		worker = NULL;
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
void workermanager::initemp()
{
	m_emparry.clear();
	std:: ifstream ifs;
	ifs.open(FILENAME);
	int id, did;
	std::string name;
	while (ifs >> id && ifs >> name && ifs >> did)
	{
		worker* worker = NULL;
		if (did == 1)
		{
			worker =new employee(id, did, name);
		}
		else if (did == 2)
		{
			worker = new manager(id, did, name);
		}
		else
		{
			worker = new boss(id, did, name);
		}
		m_emparry.push_back(worker);
	}
	ifs.close();
}
void workermanager::showworker()
{
	if (this->fileisempty)
	{
		std::cout << "文件为空或不存在！" << std::endl;
	}
	else
	{
		for (int i = 0; i < m_empnum; i++)
		{
			m_emparry[i]->showperon();
		}
	}
	system("pause");
	system("cls");
}
int workermanager::isiexist(int id)
{
	int m = -1;
	for (int i = 0; i < m_empnum; i++)
	{
		if (m_emparry[i]->m_id == id)
		{
			m = i;
			break;
		}
		
	}
	return m;
}
void workermanager::deleteemp()
{
	if (fileisempty)
	{
		std::cout << "不存在职工可以删除！" << std::endl;
	}
	else
	{
		std::cout << "请输入你想删除的职工编号：" << std::endl;
		int id;
		std::cin >> id;
		int is = isiexist(id);
		if (is == -1)
		{
			std::cout << "该编号的职工不存在！" << std::endl;
		}
		else
		{
			m_emparry.erase(m_emparry.begin() + is);
			m_empnum--;
		}
		this->addfile();
		std::cout << "删除成功！" << std::endl;
	}
	system("pause");
	system("cls");
}
void workermanager::modemp()
{
	if (fileisempty)
	{
		std::cout << "文件为空或未创建文件！" << std::endl;
	}
	else
	{
		std::cout << "请输入想要修改的职工编号" << std::endl;
		int id;
		std::cin >> id;
		int is = this->isiexist(id);
		if (is == -1)
		{
			std::cout << "修改失败，查无此人！" << std::endl;
		}
		else
		{
			int newid;
			int newdepid;
			std::string newname;
			delete m_emparry[is];
			std::cout << "请输入新的职工编号："<<std::endl;
			std::cin >> newid;
			std::cout << "请输入新的名字：" << std::endl;
			std::cin >> newname;
			std::cout << "请输入新的部门编号" << std::endl;
			std::cout << "1.普通职工" << std::endl;
			std::cout << "2.经理" << std::endl;
			std::cout << "3.老板" << std::endl;
			std::cin >> newdepid;
			worker* worker = NULL;
			switch (newdepid)
			{
			case 1:
				worker = new employee(newid, newdepid, newname);
				break;
			case2:
				worker = new manager(newid, newdepid, newname);
				break;
			case3:
				worker = new boss(newid, newdepid, newname);
				break;
			default:
				break;
			}
			m_emparry[is] = worker;
			this->addfile();
			std::cout << "修改成功！" << std::endl;
		}
	}
	system("pause");
	system("cls");
}
void workermanager::findemp()
{
	if (fileisempty)
	{
		std::cout << "文件不存在或者为空！" << std::endl;
	}
	else
	{
		std::cout << "请输入查找方式" << std::endl;
		std::cout << "按工号查找请按1" << std::endl;
		std::cout << "按姓名查找请按2" << std::endl;
		int mod;
		std::cin >> mod;
		if (mod == 1)
		{
			std::cout << "请输入你要查找的工号" << std::endl;
			int id;
			std::cin >> id;
			int judge = isiexist(id);
			if (judge != -1)
			{
				std::cout << "查找成功！工号为" << judge << "的员工信息如下" << std::endl;
				m_emparry[judge]->showperon();
			}
			else
			{
				std::cout << "查找失败，查无此人！" << std::endl;
			}
		}
		else if (mod == 2)
		{
			std::string name;
			std::cout << "请输入你要查询的人的姓名" << std::endl;
			std::cin >> name;
			bool is = false;
			for (int i = 0; i < m_empnum; i++)
			{
				if (name == m_emparry[i]->m_name)
				{
					if (!is)
					{
						std::cout << "你要查询的姓名为" << name << "的员工信息如下：" << std::endl;
					}
					m_emparry[i]->showperon();
					is = true;
				}
			}
			if (!is)
			{
				std::cout << "查无此人！" << std::endl;
			}
		}
		else
		{
			std::cout << "输入错误，请重新输入！" << std::endl;
		}
	}
	system("pause");
	system("cls");
}
void workermanager::sortemp()
{
	if (fileisempty)
	{
		std::cout << "文件为空或不存在！" << std::endl;
	}
	else
	{
		std::cout << "请输入按工号排序的方法" << std::endl;
		std::cout << "按升序排列请按1" << std::endl;
		std::cout << "按照降序排列请按2" << std::endl;
		int choose;
		std::cin >> choose;
		int j;
		for (int i = 0; i < m_empnum; i++)
		{
			int maxormin = i;
			for (j = i + 1; j < m_empnum; j++)
			{
				if (choose == 1)
				{
					if (m_emparry[i]->m_id >m_emparry[j]->m_id)
					{
						maxormin = j;
					}
				}
				else if (choose == 2)
				{
					if (m_emparry[i]->m_id< m_emparry[j]->m_id)
					{
						maxormin = j;
					}
				}
			
			}
			worker* temp = m_emparry[i];
			m_emparry[i] = m_emparry[maxormin];
			m_emparry[maxormin] = temp;
		}
		std::cout << "排序成功！序列如下" << std::endl;
		showworker();
		addfile();
	}
	system("pause");
	system("cls");
}
void workermanager::clearemp()
{
	cout << "确定清空数据吗？" << endl;
	cout << "1.确定" << endl;
	cout << "2.返回" << endl;
	int is;
	std::cin >> is;
	if (is == 1)
	{
		std::ofstream ofs;
		ofs.open(FILENAME, std::ios::trunc);
		for (int i = 0; i < m_empnum; i++)
		{
			delete m_emparry[i];
		}
		m_emparry.clear();
		m_empnum = 0;
		fileisempty = true;
		cout << "清空成功！" << endl;
	}
	system("pause");
	system("cls");
}