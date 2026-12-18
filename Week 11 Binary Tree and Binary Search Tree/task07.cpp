#include <iostream>
using namespace std;
int largestIndex(int arr[],int n,int i,int maxIndex) {
    if (i == n) {
        return maxIndex;
    }
    if (arr[i] > arr[maxIndex]) {
        maxIndex = i;
    }
    return largestIndex(arr, n, i + 1, maxIndex);
}
bool subsetSum(int arr[],int n,int index,int target) {
    if (target == 0) {
        return true;
    }
    if (index == n||target < 0) {
        return false;
    }
    return subsetSum(arr, n,index + 1,target - arr[index]) ||
        subsetSum(arr,n,index + 1,target);
}
int findMagic(int arr[],int n) {
    if (n == 0) {
        return -1;
    }
    int index = largestIndex(arr,n,0,0);
    int largest = arr[index];
    int remaining[100];
    int j = 0;
    for (int i = 0; i < n; i++) {
        if (i != index) {
            remaining[j] = arr[i];
            j++;
        }
    }
    if (subsetSum(remaining, j,0,largest)) {
        return largest;
    }
    return findMagic(remaining, j);
}
int main() {
    int n, arr[100];
    cout <<"Enter number of elements:";
    cin >> n;
    cout <<"Enter array elements:";
    for (int i = 0; i < n; i++){
        cin >> arr[i];
    }
    int result = findMagic(arr,n);
    if (result != -1) {
        cout <<"Magic Number:"<<result;
    }
    else {
        cout <<"Magic Number: -1";
    }
    return 0;
}
