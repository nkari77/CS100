#include "/home/csmajs/zyang199/lab-01-setting-up-your-environment-zhenwei-s-team/header/rectangle.hpp"

void Rectangle::set_width(int w){
	this->width = w;
}

void Rectangle::set_height(int h){
	this->height = h;
}

int Rectangle::area(){
	return this->width * this->height;
}

