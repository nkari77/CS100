#include "/home/csmajs/zyang199/lab-01-setting-up-your-environment-zhenwei-s-team/header/triangle.hpp"
#include <cmath>

void Triangle::set_base(int w){
	this->base = w;
}

void Triangle::set_height(int h){
	this->height = h;
}

double Triangle::triArea(){
	return (this->base * this->height) / 2.00;
}

