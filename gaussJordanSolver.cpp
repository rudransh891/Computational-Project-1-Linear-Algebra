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



vector<vector<double>> inverse(vector<vector<double>> matrix){
    int n = matrix.size();
    vector<vector<double>> result;
    for(int i = 0; i < n; i++){
        vector<double> tmp(n);
        for(int j = 0; j < n; j++){
            if(i == j){
                tmp[j] = 1;
            }
            else{
                tmp[j] = 0;
            }
        }
        result.push_back(tmp);
    }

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
        if(i == n-1) break;
        //Code in this block performs elimination
        for(int j = i+1; j <n;j++){
            double multiplier = matrix[j][i]/matrix[i][i];
            matrix[j] = combineRows(matrix[i], matrix[j], -multiplier, 1);
            result[j] = combineRows(result[i], result[j], -multiplier, 1);
        }
    }

    // This part makes it a diagonal matrix
    for(int i = 0; i < n;i++){
        for(int j = i-1; j >=0; j--){
            double multiplier = matrix[j][i]/matrix[i][i];
            matrix[j] = combineRows(matrix[i], matrix[j], -multiplier, 1);
            result[j] = combineRows(result[i], result[j], -multiplier, 1);
        }
    }

    //This part turn diagonal to identity
    for(int i = 0; i < n; i++){
        double multiplier = 1/matrix[i][i];
        matrix[i][i] = 1;
        result[i] = combineRows(result[i], result[i], multiplier, 0);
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

    vector<vector<double>> matrix = inputMatrix(3);
    printMatrix(inverse(matrix));

    return 0;
}