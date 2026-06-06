#include <iostream>
#include "/home/csmajs/zyang199/lab-01-setting-up-your-environment-zhenwei-s-team/header/rectangle.hpp"

using namespace std;

int main()
{
	Rectangle rect;
	rect.set_width(15);
	rect.set_height(30);
	cout << "Rectangle area: " << rect.area() << endl;
	return 0;

}

