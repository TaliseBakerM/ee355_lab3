#include <iostream>
#include <vector>
#include <fstream>
#include <time.h>
using namespace std;

// Making a class called matrix to store the matrix as a variable
class Matrix {
    public:
        int size;
        vector<vector<int> > values;
    
    Matrix(int n) {
        size = n;
        values.resize(n, vector<int>(n, 0));
    }
};

// Defining a function just to simplify the addition
Matrix add(Matrix A, Matrix B) {
    Matrix sum(A.size);
    // Loop through and add
    for (int i = 0; i < A.size; i++) {
        for (int j = 0; j < A.size; j++) {
            sum.values[i][j] = A.values[i][j] + B.values[i][j];
        }
    }
    return sum;
}

// Defining a function just to simplify the subtraction
Matrix subtract(Matrix A, Matrix B) {
    Matrix sum(A.size);
    // Loop through and add
    for (int i = 0; i < A.size; i++) {
        for (int j = 0; j < A.size; j++) {
            sum.values[i][j] = A.values[i][j] - B.values[i][j];
        }
    }
    return sum;
}

// Define the function for divide and conquer
Matrix divideAndConquer(Matrix A, Matrix B) {
    // First, check if it is 1x1 matrix
    int n = A.size;
    Matrix C(n);

    if (n == 1) {
        C.values[0][0] = A.values[0][0] * B.values[0][0];
        return C;
    }

    // Now partition the matrix into blocks of size / 2
    // Here im assuming that the matrix is 2^n x 2^n cause when i read in the matrix im going to fix that issue
    // I think that is easiest because I have to do it for both functions
    int k = n / 2;

    Matrix A11(k), A12(k), A21(k), A22(k), B11(k), B12(k), B21(k), B22(k);

    for (int i = 0; i < k; i++) {
        for (int j = 0; j < k; j++) {
            // The 11 entry is the first k rows and k columns
            // The 12 entry is the first k rows and last k columns
            // The 21 entry is the first k columns and last k rows
            // The 22 entry is the last k columns and rows
            A11.values[i][j] = A.values[i][j];
            A12.values[i][j] = A.values[i][j + k];
            A21.values[i][j] = A.values[i + k][j];
            A22.values[i][j] = A.values[i + k][j + k];

            B11.values[i][j] = B.values[i][j];
            B12.values[i][j] = B.values[i][j + k];
            B21.values[i][j] = B.values[i + k][j];
            B22.values[i][j] = B.values[i + k][j + k];

        }
    }

    // Now add the matrices to get C
    Matrix C11 = add(divideAndConquer(A11, B11), divideAndConquer(A12, B21));
    Matrix C12 = add(divideAndConquer(A11, B12), divideAndConquer(A12, B22));
    Matrix C21 = add(divideAndConquer(A21, B11), divideAndConquer(A22, B21));
    Matrix C22 = add(divideAndConquer(A21, B12), divideAndConquer(A22, B22));

    // Assemble C
    for (int i = 0; i < k; i++) {
        for (int j = 0; j < k; j++) {
            // Put the matrices into the C
            C.values[i][j] = C11.values[i][j];     
            C.values[i][j + k] = C12.values[i][j];  
            C.values[i + k][j] = C21.values[i][j];       
            C.values[i + k][j + k] = C22.values[i][j]; 
        }
    }

    return C;

}

int nextPowerOfTwo(int n) {
    int p = 1;
    while (p < n) {
        p *= 2;
    }
    return p;
}


// Write a function to do the Strassen's Method
Matrix strassen(Matrix A, Matrix B) {
    int n = A.size;
    Matrix C(n);

    // Check the case n = 1
    if (n == 1) {
        C.values[0][0] = A.values[0][0] * B.values[0][0];
        return C;
    }

    // Partition into the same matrices as before
    int k = n / 2;

    Matrix A11(k), A12(k), A21(k), A22(k), B11(k), B12(k), B21(k), B22(k);

    for (int i = 0; i < k; i++) {
        for (int j = 0; j < k; j++) {
            // The 11 entry is the first k rows and k columns
            // The 12 entry is the first k rows and last k columns
            // The 21 entry is the first k columns and last k rows
            // The 22 entry is the last k columns and rows
            A11.values[i][j] = A.values[i][j];
            A12.values[i][j] = A.values[i][j + k];
            A21.values[i][j] = A.values[i + k][j];
            A22.values[i][j] = A.values[i + k][j + k];

            B11.values[i][j] = B.values[i][j];
            B12.values[i][j] = B.values[i][j + k];
            B21.values[i][j] = B.values[i + k][j];
            B22.values[i][j] = B.values[i + k][j + k];

        }
    }

    // Compute M1 through M7 
    Matrix M1 = strassen(add(A11, A22), add(B11, B22));
    Matrix M2 = strassen(add(A21, A22), B11);
    Matrix M3 = strassen(A11, subtract(B12, B22));
    Matrix M4 = strassen(A22, subtract(B21, B11));
    Matrix M5 = strassen(add(A11, A12), B22);
    Matrix M6 = strassen(subtract(A21, A11), add(B11, B12));
    Matrix M7 = strassen(subtract(A12, A22), add(B21, B22));

    // Calculate the four partitions of C
    Matrix C11 = add(subtract(add(M1, M4), M5), M7);
    Matrix C12 = add(M3, M5);
    Matrix C21 = add(M2, M4);
    Matrix C22 = add(subtract(add(M1, M3), M2), M6);

    // Put together matrix C
    for (int i = 0; i < k; i++) {
        for (int j = 0; j < k; j++) {
            C.values[i][j] = C11.values[i][j];
            C.values[i][j + k] = C12.values[i][j];
            C.values[i + k][j] = C21.values[i][j];
            C.values[i + k][j + k] = C22.values[i][j];
        }
    }

    return C;

}





int main() {
    ifstream fileInput("input.txt");

    int n;
    fileInput >> n;

    Matrix A(n), B(n);

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            fileInput >> A.values[i][j];
        }
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            fileInput >> B.values[i][j];
        }
    }

    fileInput.close();

    // Pad with 0s 
    int m = nextPowerOfTwo(n);
    Matrix A2(m), B2(m);

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            A2.values[i][j] = A.values[i][j];
            B2.values[i][j] = B.values[i][j];
        }
    }

    // Calculate the runnning time for this method
    time_t start, end;
    start = clock();
    Matrix C1 = divideAndConquer(A2, B2);
    end = clock();
    double run_time_m1 = end - start;

    // Output into the file
    ofstream outputFileM1("output_m1.txt");

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++)
            outputFileM1 << C1.values[i][j] << " ";
        outputFileM1 << "\n";
        
    }

    outputFileM1.close();

    // Calculate with strassen and do run time
    start = clock();
    Matrix C2 = strassen(A2, B2);
    end = clock();
    double run_time_m2 = end - start;

    // Output into the file for the second method
    ofstream outputFileM2("output_m2.txt");

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++)
            outputFileM2 << C2.values[i][j] << " ";
        outputFileM2 << "\n";
        
    }

    outputFileM2.close();
    
    // Output the Q3 file
    ofstream timeFile("output_q3.txt");
    timeFile << run_time_m1 << " " << run_time_m2;
    timeFile.close();

}
