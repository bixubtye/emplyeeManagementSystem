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
			wm.showworker();
			break;
		case 3:
			wm.deleteemp();
			break;
		case 4:
			wm.modemp();
			break;
		case 5:
			wm.findemp();
			break;
		case 6:
			wm.sortemp();
			break;
		case 7:
			wm.clearemp();
			break;
		default:
			system("cls");
			break;
		}
	}
}