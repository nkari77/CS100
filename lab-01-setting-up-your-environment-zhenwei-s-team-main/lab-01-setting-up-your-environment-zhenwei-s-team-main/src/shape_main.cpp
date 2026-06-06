#include <iostream>
#include <string>
#include "/home/csmajs/zyang199/lab-01-setting-up-your-environment-zhenwei-s-team/header/rectangle.hpp"
#include "/home/csmajs/zyang199/lab-01-setting-up-your-environment-zhenwei-s-team/header/triangle.hpp"
#include <cmath>

using namespace std;

int main()
{
    Rectangle rect;
    Triangle tria;

    char userInput;
    int userWidth, userHeight, userBase;

    cout << "Is this a rectangle or a triangle?" << endl;
    cout << "Enter R(Rectangle) or T(Trangle)." << endl;


    cin >> userInput;

    if(userInput == 'R'){
        cout << "You chose a rectangle, input its width, then height."  << endl;
        cin >> userWidth;
        cin >> userHeight;
        rect.set_width(userWidth);
        rect.set_height(userHeight);
        cout << "Rectangle area: " << rect.area() << endl;
    } 

    else if(userInput == 'T'){
        cout << "You chose a triangle, input its base, then height"  << endl;
        cin >> userBase;
        cin >> userHeight;
        tria.set_base(userBase);
        tria.set_height(userHeight);
        cout << "Triangle area: " << tria.triArea() << endl;
    }  
    
      
    return 0;
}
