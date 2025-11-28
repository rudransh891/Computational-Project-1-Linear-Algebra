#include <vector>
#include <iostream>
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
vector<double> combineRows(vector<double> row1, vector<double> row2, int c1, int c2){
    vector<double> result;
    for(int i = 0; i < row1.size(); i++){
        result.push_back(c1*row1[i] + c2*row2[i]);
    }
    return result;
}



vector<vector<double>> inverse(vector<vector<double>> matrix){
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
        double multiplier = matrix[i][i+1]/matrix[i][i];
        matrix[i+1] = combineRows(matrix[i], matrix[i+1], -multiplier, 1);
    }

    return matrix;

}

void printMatrix(vector<vector<double>> &matrix){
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
    inverse(matrix);
    printMatrix(matrix);

    return 0;
}