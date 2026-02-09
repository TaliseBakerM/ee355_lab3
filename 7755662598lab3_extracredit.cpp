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

int nextPowerOfTwo(int n) {
    int p = 1;
    while (p < n) {
        p *= 2;
    }
    return p;
}

// Define a func to handle the naive multiplication that occurs after the cutoff
Matrix naiveMultiply(Matrix A, Matrix B) {
    int n = A.size;
    Matrix C(n);

    // requires 3 loops
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            int sum = 0;
            for (int k = 0; k < n; k++) {
                sum += A.values[i][k] * B.values[k][j];
            }
            C.values[i][j] = sum;
        }
    }
    return C;
}


// Write a function to do the Strassen's Method using the cutoff thing
Matrix strassen(Matrix A, Matrix B, int cutoff) {
    int n = A.size;
    Matrix C(n);

    // Check the case n = 1
    if (n == 1) {
        C.values[0][0] = A.values[0][0] * B.values[0][0];
        return C;
    }

    // stop recursion early
    if (n <= cutoff) {
        C = naiveMultiply(A, B);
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
    Matrix M1 = strassen(add(A11, A22), add(B11, B22), cutoff);
    Matrix M2 = strassen(add(A21, A22), B11, cutoff);
    Matrix M3 = strassen(A11, subtract(B12, B22), cutoff);
    Matrix M4 = strassen(A22, subtract(B21, B11), cutoff);
    Matrix M5 = strassen(add(A11, A12), B22, cutoff);
    Matrix M6 = strassen(subtract(A21, A11), add(B11, B12), cutoff);
    Matrix M7 = strassen(subtract(A12, A22), add(B21, B22), cutoff);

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
    // Take in file inputs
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


    // Open a .txt file to store the data in it for the times
    ofstream timeFile("cutoff_time.txt");

    clock_t start, end;
    // loop through values of h
    for (int h = 0; h <= log2(m); h++) {
        int cutoff = 2 ^ h;

        start = clock();
        Matrix C = strassen(A2, B2, cutoff);
        end = clock();

        double time = double(end - start);

        timeFile << h << " " << time << "\n";
        
    }

    timeFile.close();

}
