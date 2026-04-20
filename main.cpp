#include <iostream>
#include <fstream>
#include <cmath>
#include <cstring>

#define _USE_MATH_DEFINES

int main() {
    float xd, yd,zd;
    float targetX, targetY;
    float attackSpeed;
    float accelerationPath;
    char ammo_name[15];

    std::ifstream inputFile("input.txt");
    if (!inputFile.is_open()) {
        std::cerr << "Failed to open input.txt" << std::endl;
        return 1;
    }
    inputFile >> xd >> yd >> zd >> targetX >> targetY >> attackSpeed >> accelerationPath >> ammo_name;
    inputFile.close();

    float m, d, l;

    if (strcmp(ammo_name, "VOG-17") == 0) {
        m = 0.35; d = 0.07; l = 0.0;
    } else if (strcmp(ammo_name, "M67") == 0) {
        m = 0.6; d = 0.10; l = 0.0;
    } else if (strcmp(ammo_name, "RKG-3") == 0) {
        m = 1.2; d = 0.10; l = 0.0;
    } else if (strcmp(ammo_name, "GLIDING-VOG") == 0) {
        m = 0.45; d = 0.10; l = 1.0;
    } else if (strcmp(ammo_name, "GLIDING-RKG") == 0) {
        m = 1.4; d = 0.10; l = 1.0;
    } else {
        std::cerr << "Unnknown ammo type" << std::endl;
        return 1;
    }
    
    float g = 9.81;
    float a = d*g*m - 2*d*d*l*attackSpeed;
    float b = -3*g*m*m + 3*d*l*m*attackSpeed;
    float c = 6*m*m*zd;
    float p = -(b*b) / (3*a*a);
    float q = 2*(b*b*b) / (27*a*a*a) +c/a;
    if (p >= 0) {
    std::cerr << "Invalid p value (no three real roots), check input parameters." << std::endl;
    return 1;
   }
    float cosArg = 3*q / (2*p) * sqrt(-3/p);
    
    if (cosArg < -1.0f || cosArg > 1.0f) {
    std::cerr << "acos argument out of range, check input parameters." << std::endl;
    return 1;
    }
    float phi = acos(cosArg);
    float t = 2*sqrt(-p/3) * cos((phi + 4*M_PI) / 3) - b/(3*a);
    
    //Перевірка на від'ємний час падіння боєприпасу
    if (t <= 0) {
        std::cerr << "Negative time calculated, check input parameters." << std::endl;
        return 1;
    }
    float t2 = t*t;
    float t3 = t2*t;
    float t4 = t3*t;
    float t5 = t4*t;
    float l2 = l*l;
    float l4 = l2*l2;

    float h = attackSpeed*t
        - t2*d*attackSpeed/(2*m)
        + t3*(6*d*g*l*m - 6*d*d*(l2-1)*attackSpeed)/(36*m*m)
        + t4*(-6*d*d*l*(1+l2+l4)*m + 3*d*l2*(1+l2)*attackSpeed + 6*d*d*l4*(1+l2)*attackSpeed)/(36*(1+l2)*(1+l2)*m*m*m)
        + t5*(3*d*d*g*l*m - 3*d*d*l2*(1+l2)*attackSpeed)/(36*(1+l2)*m*m*m*m);
       
    //Перевіркаа на від'ємну горизонтальну відстань польоту боєприпасу   
    if (h <= 0) {
        std::cerr << "Negative distance calculated, check input parameters." << std::endl;
        return 1;
    } 
    float D = sqrt((targetX - xd)*(targetX - xd) + (targetY - yd)*(targetY - yd));
    
    //Перевірка на відʼємну відстань від дрона до цілі
    if (D < 0) {
        std::cerr << "Negative distance to target, check input parameters." << std::endl;
        return 1;
    }
    //Корекція початкової позиції дрона, якщо він знаходиться безпосередньо над ціллю.

    if (fabs(D) < 1e-6) {
        xd = xd - h - accelerationPath; //Зміщуємо дрон назад по осі Х на відстань, достатню для скиду боєприпасу
        D = h + accelerationPath;
    }
    
    

   //Перевірка достатньої відстані (необхідності маневру)
    std::ofstream outputFile("output.txt");
    if (h + accelerationPath > D) {
        outputFile << targetX - (targetX - xd) * (h + accelerationPath) / D
                   << " "
                   << targetY - (targetY - yd) * (h + accelerationPath) / D
                   << std::endl;
    }
    
    float ratio = (D -h) / D;
    float fireX = xd + (targetX - xd) * ratio;
    float fireY = yd + (targetY - yd) * ratio;  
    
    outputFile << fireX << " " << fireY << std::endl;
    outputFile.close();
    
    return 0;
    }
        
     


      
    
