#include<iostream>
#include<string>
#include<iomanip>
#include<limits>
#include<fstream>
using namespace std;

struct Date 
{
    int day;
    int month;
    int year;
};

class CarRentalSystem
 {
private:
	
    static int bookingCounter;
    int bookingID;
    string customerName;
    string phoneNumber;
    int customerAge;
    string licenseNumber;
    string carModel;
    int rentalDays;
    float dailyRate;
    float totalAmount;
    Date bookingDate;
    Date returnDate;
    
public:
    static string helplineNumber;
    
    CarRentalSystem() 
	{
        bookingID = ++bookingCounter;
        customerName = "";
        phoneNumber = "";
        customerAge = 0;
        licenseNumber = "";
        carModel = "";
        rentalDays = 0;
        dailyRate = 0.0;
        totalAmount = 0.0;
        bookingDate.day = 1;
        bookingDate.month = 1;
        bookingDate.year = 2025;
        returnDate.day = 1;
        returnDate.month = 1;
        returnDate.year = 2025;
    }
    
    bool inputCustomerDetails() 
	{
        cout<<"\n========== CUSTOMER REGISTRATION ==========\n\n";
        name_retry:
        cout<<"Enter Customer Name:";
        getline(cin, customerName);
        
        if(customerName.length() > 50) 
		{
            cout<<"\nInvalid name, Maximum 50 characters allowed.\n";
            goto name_retry;
        }
        if(customerName.empty()) 
		{
            cout<<"\nName cannot be empty!\n";
            goto name_retry;
        }
        bool hasAlphabet = false;
        bool isValidChars = true;
        for(size_t i = 0; i < customerName.length(); i++) 
		{
            char c = customerName[i];
            if(!((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || c == ' '))
			 {
             isValidChars = false;
            }
            if((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z'))
			 {
                hasAlphabet = true;
            }
        }
        if (!isValidChars) 
		{
            cout<<"\nInvalid name,Name should contain only alphabets and spaces.\n";
            goto name_retry;
        }
        if (!hasAlphabet)
		 {
            cout<<"\nInvalid name,Name must contain at least one alphabet.\n";
            goto name_retry;
        }
        phone_retry:
        cout<<"Enter Phone Number:";
        getline(cin, phoneNumber);
        
        if(phoneNumber.length() != 10)
		 {
            cout<<"\nInvalid phone number, Must be exactly 10 digits.\n";
            goto phone_retry;
        }
        bool allDigits = true;
        for(size_t i = 0; i < 10; i++)
		 {
            char c = phoneNumber[i];
            if(c < '0' || c > '9') 
			{
                allDigits = false;
                break;
            }
        }
        if(!allDigits) 
		{
            cout<<"\nInvalid phone number, Must be all digits.\n";
            goto phone_retry;
        }
        age_retry:
        cout<<"Enter Age:";
        cin>>customerAge;
        
        if(cin.fail()) 
		{  
            cout<<"\nInvalid input, Age must be a number.\n";
            cin.clear();  
            cin.ignore(numeric_limits<streamsize>::max(), '\n');  
            goto age_retry;
        }
        if(customerAge < 18 || customerAge > 100)
		 {
            cout<<"\nInvalid age,Must be between 18 and 100 years.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            goto age_retry;
        }
        // Ignore leftover newline after successful age input
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        license_retry:
        cout<<"Enter Driving License Number:";
        getline(cin, licenseNumber);
        
        if(licenseNumber.length() != 15)
		 {
            cout<<"\nInvalid, License must be exactly 15 characters (e.g., XY1220190005174).\n";
            goto license_retry;
        }
        bool isValid = true;
        for(size_t i = 0; i < 15; i++) 
		{
            char ch = licenseNumber[i];
            if(i < 2) 
			{
                if(!((ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z'))) 
				{
                    isValid = false;
                    break;
                }
            } 
			else 
			{
                if(!(ch >= '0' && ch <= '9')) 
				{
                    isValid = false;
                    break;
                }
            }
        }
        if(!isValid) 
		{
            cout<<"\nInvalid license format. First two characters must be letters, rest must be digits.\n";
            goto license_retry;
        }
        
        
       date_retry:
        cout<<"\nEnter Booking Date (DD MM YYYY):";
        cin>>bookingDate.day>>bookingDate.month>>bookingDate.year;
        
        if(cin.fail())
		 {  
            cout<<"\nInvalid input! Date must be numbers in DD MM YYYY format.\n";
            cin.clear();  
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); 
            goto date_retry;
        }
        
       
        if(bookingDate.month < 1 || bookingDate.month > 12) 
		{
            cout<<"\nInvalid date, Month must be between 1 and 12.\n";
            goto date_retry;
        }
        if(bookingDate.year < 2025 || bookingDate.year > 2027) 
		{  
            cout<<"\nInvalid date, Year must be between 2025 and 2027.\n";
            goto date_retry;
        }
        if(bookingDate.day < 1) 
		{
            cout<<"\nInvalid date, Day must be at least 1.\n";
            goto date_retry;
        }
       
        bool validDay = true;
        if(bookingDate.month == 4 || bookingDate.month == 6 || bookingDate.month == 9 || bookingDate.month == 11)
		 {
            if(bookingDate.day > 30)
			 {
                cout<<"\nInvalid date! This month has only 30 days.\n";
                validDay = false;
            }
        } 
		else if (bookingDate.month == 2) 
		{
            if(bookingDate.year % 4 == 0) 
			{ 
                if (bookingDate.day > 29) 
				{
                    cout<<"\nInvalid date for February in leap year!\n";
                    validDay = false;
                }
            } else 
			{
                if(bookingDate.day > 28) 
				{
                    cout<<"\nInvalid date for February!\n";
                    validDay = false;
                }
            }
        } 
		else
		 { 
            if(bookingDate.day > 31) 
			{
                cout<<"\nInvalid date,This month has only 31 days.\n";
                validDay = false;
            }
        }
        
        if (!validDay) 
		{
            goto date_retry;
        }
        
        return true; 
    }
    
    void selectCar() 
	{
        cout<<"\n========== CAR SELECTION ==========\n\n";
        cout<<"Available Cars:\n";
        cout<<"1. Maruti Alto 800 (Rs. 1000/day)\n";
        cout<<"2. Honda City (Rs. 2000/day)\n";
        cout<<"3. Thar (Rs. 4000/day)\n";
        
        
    car_retry:
        cout<<"\nSelect car (1-3):";
        int carChoice;
        cin>>carChoice;
        
        if(cin.fail()) 
		{  
            cout<<"\nInvalid input,Please enter a number between 1-3.\n";
            cin.clear();  
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); 
            goto car_retry;
        }
        
        if (carChoice == 1) 
		{
            carModel = "Maruti Alto 800";
            dailyRate = 1000;
        } 
		else if (carChoice == 2)
		 {
            carModel = "Honda City";
            dailyRate = 2000;
        } 
		else if (carChoice == 3) 
		{
            carModel = "Thar";
            dailyRate = 4000;
        } 
		else
		 {
            cout<<"Invalid choice! Please select between 1-3.\n";
            goto car_retry;  
        }
        
        
        bool validRentalDays = false;
        while (!validRentalDays) 
		{
            cout<<"\nEnter number of rental days (1-7):";
            cin>>rentalDays;
            
            if(cin.fail()) 
			{  
                cout<<"\nInvalid input! Please enter a number between 1-7.\n";
                cin.clear();  
                cin.ignore(numeric_limits<streamsize>::max(), '\n');  
                continue;  
            }
            
            if (rentalDays < 1)
			 {
                cout<<"Minimum rental period is 1 day. Please re-enter.\n";
            }
			 else if (rentalDays > 7) 
			 {
                cout<<"Maximum rental period is 7 days. Please re-enter.\n";
            } 
			else 
			{
                validRentalDays = true;
            }
        }
    }
    
    void calculateReturnDate()
	 {
  
        returnDate = bookingDate;
        returnDate.day += rentalDays;
        if(returnDate.month == 2) {
            if(returnDate.year % 4 == 0) 
			{  
                if(returnDate.day > 29)
				 {
                    returnDate.day -= 29;
                    returnDate.month++;
                }
            } 
			else 
			{
                if(returnDate.day > 28) 
				{
                    returnDate.day -= 28;
                    returnDate.month++;
                }
            }
        } 
		else if(returnDate.month == 4 || returnDate.month == 6 || returnDate.month == 9 || returnDate.month == 11) 
	{
            if (returnDate.day > 30) 
			{
                returnDate.day -= 30;
                returnDate.month++;
            }
        }
		 else
		 {
            if(returnDate.day > 31)
			 {
                returnDate.day -= 31;
                returnDate.month++;
            }
        }
        
        
        if(returnDate.month > 12) 
		{
            returnDate.month = 1;
            returnDate.year++;
        }
    }
    
    void calculateTotalCost() 
	{
        calculateReturnDate();
        totalAmount = dailyRate * rentalDays;
    }
    
    void displayInvoice() 
	{
        cout<<"\n================================" << endl;
        cout<< "         RENTAL INVOICE         " << endl;
        cout<< "================================" << endl;
        
        cout<<"\nBooking ID:#" << bookingID << endl;
        cout<<"Booking Date:" << bookingDate.day << "/" << bookingDate.month << "/" << bookingDate.year << endl;
        
        cout<<"\n--- Customer Details ---\n";
        cout<<"Name:" << customerName<<endl;
        cout<<"Phone:" << phoneNumber<<endl;
        cout<<"Age:" << customerAge<< " years" <<endl;
        cout<<"License No:" <<licenseNumber<<endl;
        
        cout<<"\n--- Car Details ---\n";
        cout<<"Model:" << carModel << endl;
        cout<<"Daily Rate:Rs." << fixed << setprecision(2)<<dailyRate<<endl;
        cout<<"Rental Days:" << rentalDays << " days" <<endl;
        cout<<"Return Date:" << returnDate.day << "/" 
             << returnDate.month << "/" << returnDate.year <<endl;
        
        cout<<"\n=============== Cost Breakdown=================\n";
        cout<< "Total Amount(including all taxes):Rs." << fixed <<setprecision(2)<<totalAmount<<endl;
        cout<< "===============================================" <<endl;
        
        cout<<"\n--- Terms & Conditions ---\n";
        cout<<"1. Late return charges: Rs. 500 per day\n";
        cout<<"2. Fuel charges not included\n";
        cout<<"3. Valid ID and license required at pickup\n";
        cout<<"4. For assistance, contact our helpline:"<<helplineNumber<<endl;

        ofstream file("bookings.txt", ios::app);
        if (file.is_open()) 
		{
            file<<"Booking ID:"<< bookingID<<endl;
            file<<"Customer:"<< customerName<<endl;
            file<<"Car: "<< carModel<<endl;
            file<<"Booking Date:"<< bookingDate.day << "/" <<bookingDate.month << "/" << bookingDate.year << endl;
            file<<"Rental Days:"<< rentalDays << " days"<<endl;
            file<<"Return Date:"<< returnDate.day << "/"<<returnDate.month << "/"<<returnDate.year<<endl;
            file<<"Total: Rs."<< totalAmount <<endl;
            file<<"----------------------"<<endl;
            file.close();
        }
    }
    
    void confirmBooking() {
        char confirm;
        cout<<"\nConfirm booking? (Y/N):";
        cin>>confirm;
        
        if(confirm == 'Y' || confirm == 'y') {
            cout<<"\n*** BOOKING CONFIRMED! ***\n";
        } else {
            cout<<"\nBooking cancelled.\n";
        }
    }
};


int CarRentalSystem::bookingCounter=0;
string CarRentalSystem::helplineNumber ="1800-123-4568";

int main() 
{
    char continueRenting = 'y';
    cout<<"********************************************"<< endl;
    cout<<" WELCOME TO BHARAT RIDE CAR RENTAL SYSTEM"<< endl;
    cout<<"********************************************"<< endl;
    
    while(continueRenting == 'y' || continueRenting == 'Y') 
	{
        CarRentalSystem rental;
        
        if(!rental.inputCustomerDetails())
		 {
            cout<<"\nWould you like to try again? (Y/N):";
            cin>>continueRenting;
            continue;
        }
        
        rental.selectCar();
        rental.calculateTotalCost();
        rental.displayInvoice();
        rental.confirmBooking();
        cout<<"\nAnother booking? (Y/N):";
        cin>>continueRenting;
    }
    cout<<"\nThank you! Have a safe journey!\n";
    return 0;
}
