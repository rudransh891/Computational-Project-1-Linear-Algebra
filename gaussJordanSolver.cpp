#include <vector>
#include <iostream>
#include <cmath>
using namespace std;

vector<vector<double>> inputMatrix(int n){
    vector<vector<double>> matrix;
    for(int i = 0; i < n;i++){
        vector<double> tmp(n);
        for(auto &i:tmp){
            cin >> i;
        }
        matrix.push_back(tmp);
    }
    return matrix;
}

//This function will help us compute linear combinations of any two rows.
//For ex, combineRows(row1, row2, c1, c2) = c1*(row1) + c2*(row2)
vector<double> combineRows(vector<double> row1, vector<double> row2, double c1, double c2){
    vector<double> result;
    for(int i = 0; i < row1.size(); i++){
        double tmp = c1*row1[i] + c2*row2[i];

        //Fix for non invertible matrices not being detected due to floating error
        if(fabs(tmp) < 1e-10){
            tmp = 0;
        }
        result.push_back(tmp);
    }
    return result;
}

vector<double> gaussJordanEliminiation(vector<vector<double>> matrix, vector<double> result){
    int n = matrix.size();

    //This part makes a diagonal matrix
    for(int i = 0; i < n; i++){
        //Code in this block checks if I need to permute, and if yes it permutes if it is possible.
        if(matrix[i][i] == 0){
            bool validPermutationExists = false;
            for(int j = i+1; j < n;j++){
                if(matrix[j][i] != 0){
                    validPermutationExists = true;
                    swap(matrix[i], matrix[j]);
                    swap(result[i], result[j]);
                    break;
                }
            }
            if(!validPermutationExists){
                cout << "non-invertible" << endl;
                return {};
            }
        }
        //Code in this block performs elimination
        for(int j = i+1; j <n;j++){
            double multiplier = matrix[j][i]/matrix[i][i];
            matrix[j] = combineRows(matrix[i], matrix[j], -multiplier, 1);
            result[j] = -multiplier * result[i] + result[j];
        }
    }

    // This part makes it a diagonal matrix
    for(int i = 0; i < n;i++){
        for(int j = i-1; j >=0; j--){
            double multiplier = matrix[j][i]/matrix[i][i];
            matrix[j] = combineRows(matrix[i], matrix[j], -multiplier, 1);
            result[j] = -multiplier * result[i] + result[j];
        }
    }

    //This part turn diagonal to identity
    for(int i = 0; i < n; i++){
        double multiplier = 1/matrix[i][i];
        matrix[i][i] = 1;
        result[i] = result[i] * multiplier;
    }
    return result;

}

void printMatrix(vector<vector<double>> matrix){
    for(auto &row:matrix){
        for(auto &i:row){
            cout << i << " ";
        }
        cout << endl;
    }
}

int main(){
    int n = 3;
    cout << "Input number of unknowns: " << endl;
    cin >> n;
    cout << "Input coefficientes in matrix form: \n";
    vector<vector<double>> matrix = inputMatrix(n);
    cout << "input the RHS column: " << endl;
    vector<double> b(n);
    for(auto &i:b){
        cin >> i;
    }
    
    vector<double> result = gaussJordanEliminiation(matrix, b);
    for(int i = 0; i < n; i++){
        cout << "x" << i+1 << " = " << result[i] << endl;
    }
    

    return 0;
}