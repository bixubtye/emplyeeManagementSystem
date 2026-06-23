#include"manager.h"
#include<string>
manager::manager(int id, int depid, std::string name)
{
	m_id = id;
	m_depid = depid;
	m_name = name;
}
void manager::showperon()
{
	std::cout << "职工姓名:" << m_name
		<< "\t职工ID：" << m_id
		<< "\t岗位：" << getjob() << std::endl;
}
std::string manager::getjob()
{
	return "经理";
}