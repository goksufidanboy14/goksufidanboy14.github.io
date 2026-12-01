#include "functions.hpp"
#include <stdexcept>
#include <iostream>
 
// Implement each function. Keep unfinished stubs so the project still compiles.
// Do not add main(); Catch2 supplies it.
int sumArray(const int arr[], int n) {
 
    int sum = 0;
    for(int i = 0; i < n; i++){
        sum += arr[i];
    }
    return sum;
}
 
int findMax(const int arr[], int n) {
    
    int max = arr[0];
    for(int i = 1; i < n; i++){
        if(arr[i] > max){
            max = arr[i];
        }
    }
    return max;
}
 
void reverseArray(int arr[], int n) {
 
    for(int i = 0; i < n/2; i++){
        int temp = arr[i];
        arr[i] = arr[n-1-i];
        arr[n-1-i] = temp;
    }
}
 
bool isSorted(const int arr[], int n) {
 
 
    for (int i = 1; i < n; i++) {
        if (arr[i] < arr[i - 1]) {
            return false;
        }
    }
    return true;
}
 
int countGreaterThanAverage(const int arr[], int n) {
 
 
    int sum = 0;
    for (int i = 0; i < n; i++) {
        sum += arr[i];
    }
 
    double average = static_cast<double>(sum) / n;
 
    int count = 0;
    for (int i = 0; i < n; i++) {
        if (arr[i] > average) {
            count++;
        }
    }
 
    return count;
}
// ================================

// FUNCTION IMPLEMENTATIONS / main

// ================================

int main() {

    std::cout << "=== C++ Templates Lab ===\n";

    // You may add your own test calls here to experiment.

    std::cout << "maxValue(3, 7) = " << maxValue(3, 7) << "\n";

    return 0;

}
 
#include "functions.hpp"


#include <stdexcept>


// Implement each function. Keep unfinished stubs so the project still compiles.


// Do not add main(); Catch2 supplies it.


int sumArray(const int arr[], int n) {


    int sum = 0;


    for(int i = 0; i < n; i++){


        sum += arr[i];


    }


    return sum;


}


int findMax(const int arr[], int n) {


    int max = arr[0];


    for(int i = 1; i < n; i++){


        if(arr[i] > max){


            max = arr[i];


        }


    }


    return max;


}


void reverseArray(int arr[], int n) {


    for(int i = 0; i < n/2; i++){


        int temp = arr[i];


        arr[i] = arr[n-1-i];


        arr[n-1-i] = temp;


    }


}


bool isSorted(const int arr[], int n) {



    for (int i = 1; i < n; i++) {


        if (arr[i] < arr[i - 1]) {


            return false;


        }


    }


    return true;


}


int countGreaterThanAverage(const int arr[], int n) {



    int sum = 0;


    for (int i = 0; i < n; i++) {


        sum += arr[i];


    }


    double average = static_cast<double>(sum) / n;


    int count = 0;


    for (int i = 0; i < n; i++) {


        if (arr[i] > average) {


            count++;


        }


    }


    return count;


}
 
