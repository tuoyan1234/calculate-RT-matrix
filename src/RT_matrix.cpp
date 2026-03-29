#include <iostream>
#include <cmath>
#include <vector>
#include <Eigen/Dense>

int main(){
    std::cout << "----计算绕三轴的变换矩阵---" << std::endl;
    float T_x = 0.0, T_y = 0.0 , T_z = 0.0;
    std::cout << "请输入平移距离(x-y-z): ";
    std::cin >> T_x;
    std::cin >> T_y;
    std::cin >> T_z;
    // 绕x轴的旋转矩阵
    std::cout << "请输入绕X轴的旋转角度(degree): ";
    float Rotaion_x_deg;
    std::cin >> Rotaion_x_deg ;
    Rotaion_x_deg = Rotaion_x_deg / 180.0 * M_PI;
    std::vector<float> Rotation_x_Matrix(16,0);
    Rotation_x_Matrix[0] = 1;
    Rotation_x_Matrix[5] = std::cos(Rotaion_x_deg);
    Rotation_x_Matrix[6] = -std::sin(Rotaion_x_deg);
    Rotation_x_Matrix[9] = std::sin(Rotaion_x_deg);
    Rotation_x_Matrix[10] = std::cos(Rotaion_x_deg);
    Rotation_x_Matrix[3] = T_x;
    Rotation_x_Matrix[15] = 1;
    std::cout << "绕X轴的变换矩阵: " << std::endl;
    for(int index = 0; index < Rotation_x_Matrix.size(); index++){
        if(index != 0 && index %4 == 0){
            std::cout << std::endl;
        }
        std::cout << Rotation_x_Matrix[index] << " ";
    }
    std::cout << std::endl;
    // 绕y轴的旋转矩阵
    std::cout << "请输入绕Y轴的旋转角度(degree): ";
    float Rotaion_y_deg;
    std::cin >> Rotaion_y_deg;
    Rotaion_y_deg = Rotaion_y_deg / 180.0 * M_PI; 
    std::vector<float> Rotation_y_Matrix(16,0);
    Rotation_y_Matrix[0] = std::cos(Rotaion_y_deg);
    Rotation_y_Matrix[2] = std::sin(Rotaion_y_deg);
    Rotation_y_Matrix[5] = 1;
    Rotation_y_Matrix[8] = -std::sin(Rotaion_y_deg);
    Rotation_y_Matrix[10] = std::cos(Rotaion_y_deg);
    Rotation_y_Matrix[7] = T_y;
    Rotation_y_Matrix[15] = 1;
    std::cout << "绕Y轴的旋转矩阵: " << std::endl;
    for(int index = 0; index < Rotation_y_Matrix.size(); index++){
        if(index != 0 && index %4 == 0){
            std::cout << std::endl;
        }
        std::cout << Rotation_y_Matrix[index] << " ";
    }
    std::cout << std::endl;
    // 绕z轴的旋转矩阵
    std::cout << "请输入绕Z轴的旋转角度(degree): ";
    float Rotaion_z_deg;
    std::cin >> Rotaion_z_deg;
    Rotaion_z_deg = Rotaion_z_deg / 180.0 * M_PI; 
    std::vector<float> Rotation_z_Matrix(16,0);
    Rotation_z_Matrix[0] = std::cos(Rotaion_z_deg);
    Rotation_z_Matrix[1] = -std::sin(Rotaion_z_deg);
    Rotation_z_Matrix[4] = std::sin(Rotaion_z_deg);
    Rotation_z_Matrix[5] = std::cos(Rotaion_z_deg);
    Rotation_z_Matrix[10] = 1;
    Rotation_z_Matrix[11] = T_z;
    Rotation_z_Matrix[15] = 1;

    std::cout << "绕Z轴的旋转矩阵: " << std::endl;
    for(int index = 0; index < Rotation_z_Matrix.size(); index++){
        if(index != 0 && index %4 == 0){
            std::cout << std::endl;
        }
        std::cout << Rotation_z_Matrix[index] << " ";
    }
    std::cout << std::endl;
    // 将向量转换为engin矩阵
    Eigen::Matrix4f Rotation_Z_Matrix, Rotation_Y_Matrix,Rotation_X_Matrix,RT_Matrix;
    for(int index_row = 0; index_row < 4; index_row++){
        for(int index_col = 0; index_col < 4; index_col++){
            Rotation_X_Matrix(index_row,index_col) = Rotation_x_Matrix[4 * index_row + index_col];
            Rotation_Y_Matrix(index_row,index_col) = Rotation_y_Matrix[4 * index_row + index_col];
            Rotation_Z_Matrix(index_row,index_col) = Rotation_z_Matrix[4 * index_row + index_col];
        }
    }
    // 最终转换矩阵--一定先旋转然后平移，不可以转换矩阵包含平移项-连乘
    // RT_Matrix = Rotation_Z_Matrix * Rotation_Y_Matrix * Rotation_X_Matrix;----err
    Eigen::Matrix3f Rotation_x = Rotation_X_Matrix.block<3,3>(0,0);
    Eigen::Matrix3f Rotation_y = Rotation_Y_Matrix.block<3,3>(0,0);
    Eigen::Matrix3f Rotation_z = Rotation_Z_Matrix.block<3,3>(0,0);
    RT_Matrix.block<3,3>(0,0) = Rotation_z * Rotation_y * Rotation_x;
    RT_Matrix(0,3) = T_x;
    RT_Matrix(1,3) = T_y;
    RT_Matrix(2,3) = T_z;
    RT_Matrix(3,3) = 1;

    std::cout << "绕X,Y,Z顺序的最终转换矩阵: " << std::endl;
    std::cout << RT_Matrix<< std::endl;

    return 0;
}   