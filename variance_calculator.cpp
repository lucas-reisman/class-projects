#include <iostream>
#include <cmath>
using namespace std;

int main()
{
    double arr[] = {0.0, 0.0};
    double temp = 0;
    double ans = 0;
    int arrSize = 0;

    while(true) {
        double item;
        
        while(true) {
	    cout << "Enter item: ";
            cin >> item;
        
	    if (!cin) {
	        cout << "Error: invalid data\n";
	        cin.clear();
	        cin.ignore(100,'\n');
	    } else {
	        arr[arrSize] = item;
	        arrSize++;
	        cin.clear();
	        cin.ignore(100,'\n');
		break;
	    }
	}
	
	char yesno;
	while(true) {
	    cout << "Add another item?\ny = yes\nn = no\nr = delete last item\n";
	    cin >> yesno;
	    cout << endl;
	    if (yesno == 'n' || yesno == 'N') {
	        break;
	    } else { 
	        if (yesno == 'r' || yesno == 'R') {
	            arrSize--;
	            break;
	        } else if (yesno != 'y' && yesno != 'Y') {
	            cout << "Error: Invalid input\n";
	        } else { break; }
	    }
	}
	
	if (yesno == 'n' || yesno == 'N') { break; }
    }
    
    for (int j = 0; j < arrSize; j++) {
        temp += arr[j];
    }

    const double mean = temp/arrSize;
    temp = 0;
    
    for(int i = 0; i < arrSize; i++){
        temp = arr[i] - mean;
        temp *= temp;
        ans += temp;
    }
    
    temp = arrSize - 1;
    ans /= temp;

    cout << "\nVariance = " << ans << endl;
    temp = sqrt(ans);
    cout << "Standard Deviation = " << temp << endl;

    return 0;
}