#include<iostream>
#include"workermanager.h"
#include"worker.h"
#include"emploree.h"
int main()
{
	workermanager wm;
	int choice;  //代表用户选项
	while (true)
	{
		wm.showmanu();
		std:: cout << "请输入你的选项" << std::endl;
		std::cin >> choice;
		switch (choice)
		{
		case 0:
			wm.exitsystem();
			break;
		case 1:
			wm.addnewworker();
			break;
		case 2:
			break;
		case 3:
			break;
		case 4:
			break;
		case 5:
			break;
		case 6:
			break;
		case 7:
			break;
		default:
			system("cls");
			break;
		}
	}
}