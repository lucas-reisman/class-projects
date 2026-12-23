#include <iostream>
#include <cmath>
using namespace std;

int main()
{
    double arr[] = {}; // paste data here
    double temp = 0;
    double ans = 0;
    const double mean = ; // paste mean here, would have made a for loop for it but I forgot how to write the size function
    
    for(int i = 0; i < ; i++){ // paste array size in the for loop condition
        temp = arr[i] - mean;
        temp *= temp;
        ans += temp;
    }
    ans /= ; // paste array size - 1 here
    
    cout<<"Variance = " << ans << endl;
    ans = sqrt(ans);
    cout<<"Standard deviation = " << ans;

    return 0;
}