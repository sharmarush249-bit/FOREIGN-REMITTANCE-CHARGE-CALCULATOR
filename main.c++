#include <iostream>
#include <string>
#include <iomanip>
#include <stdexcept>
using namespace std;

// Person Structure
struct Person
{
    string name, country;
};

// Remittance Structure
struct Remittance
{
    Person sender, receiver;
    string currency;
    float amount, charge, tax, totalAmount;
    float exchangeRate, convertedAmount;
};

// FeeCalculator Class
class FeeCalculator
{
public:
    
    const int LIMIT = 100000;
    

    // First charge function
    float chargeFee(float amount) const
    {
        return amount * 2 / 100;
    }

    // Second charge function
    float chargeFee(float amount, string currency) const
    {
        float rate = 4;

        if(currency == "USD")
            rate = 2.5;
        else if(currency == "EUR")
            rate = 3;
        else if(currency == "GBP")
            rate = 3.5;

        return amount * rate / 100;
    }

    // Third charge function
    float chargeFee(float amount, string currency, bool promo) const
    {
        float fee = chargeFee(amount, currency);

        if(promo)
            fee = fee - fee * 10 / 100;

        return fee;
    }
};

// Manager Class
class RemittanceManager
{
    Remittance r[10];
    int count;
    FeeCalculator fc;

public:

    RemittanceManager()
    {
        count = 0;
    }

    // Add Transaction
    void addTransaction()
    {
        if(count >= 10)
        {
            cout << "\nMaximum records reached!";
            return;
        }

        cout << "\nEnter Sender Name: ";
        cin >> r[count].sender.name;

        cout << "Enter Sender Country: ";
        cin >> r[count].sender.country;

        cout << "Enter Receiver Name: ";
        cin >> r[count].receiver.name;

        cout << "Enter Receiver Country: ";
        cin >> r[count].receiver.country;

        cout << "Enter Amount: ";
        cin >> r[count].amount;

        cout << "Enter Currency (USD/EUR/GBP): ";
        cin >> r[count].currency;

        cout << "Enter Exchange Rate: ";
        cin >> r[count].exchangeRate;

        int type;
        cout << "\n1. Basic Charge";
        cout << "\n2. Currency Based Charge";
        cout << "\n3. Promotional Charge";
        cout << "\nChoose Charge Type: ";
        cin >> type;

        try
        {
            if(r[count].amount <= 0 ||
               r[count].exchangeRate <= 0)
                throw invalid_argument("Invalid Amount!");

            if(r[count].amount > fc.LIMIT)
                throw runtime_error("Amount exceeds limit!");

            if(type == 1)
                r[count].charge =
                    fc.chargeFee(r[count].amount);

            else if(type == 2)
                r[count].charge =
                    fc.chargeFee(r[count].amount,
                                 r[count].currency);

            else if(type == 3)
            {
                char promo;
                cout << "Promotional Discount (Y/N): ";
                cin >> promo;

                r[count].charge =
                    fc.chargeFee(r[count].amount,
                                 r[count].currency,
                                 (promo == 'Y' || promo == 'y'));
            }
            else
            {
                cout << "\nInvalid Charge Type!";
                return;
            }

            r[count].tax = r[count].charge * 18 / 100;

            r[count].totalAmount =
                r[count].amount +
                r[count].charge +
                r[count].tax;

            r[count].convertedAmount =
                r[count].amount * r[count].exchangeRate;

            count++;

            cout << "\nTransaction Added Successfully!";
        }
        catch(exception &e)
        {
            cout << "\nError: " << e.what();
        }
    }

    // Display Transactions
    void displayTransactions() const
    {
        if(count == 0)
        {
            cout << "\nNo transactions available!";
            return;
        }

        cout << fixed << setprecision(2);

        cout << "\n" << left
             << setw(12) << "Sender"
             << setw(12) << "Currency"
             << setw(12) << "Amount"
             << setw(12) << "Fee"
             << setw(12) << "Tax"
             << setw(12) << "Total" << endl;

        for(int i = 0; i < count; i++)
        {
            cout << left
                 << setw(12) << r[i].sender.name
                 << setw(12) << r[i].currency
                 << setw(12) << r[i].amount
                 << setw(12) << r[i].charge
                 << setw(12) << r[i].tax
                 << setw(12) << r[i].totalAmount
                 << endl;
        }
    }

    // Total Records
    void totalRecords() const
    {
        cout << "\nTotal Transactions: " << count;
    }
};

// Main Function
int main()
{
    RemittanceManager obj;
    int choice;

    do
    {
        cout << "\n\n===== FOREIGN REMITTANCE CALCULATOR =====";
        cout << "\n1. Add Transaction";
        cout << "\n2. Display Transactions";
        cout << "\n3. Total Records";
        cout << "\n4. Exit";

        cout << "\nEnter Choice: ";
        cin >> choice;

        switch(choice)
        {
            case 1:
                obj.addTransaction();
                break;

            case 2:
                obj.displayTransactions();
                break;

            case 3:
                obj.totalRecords();
                break;

            case 4:
                cout << "\nThank You!";
                break;

            default:
                cout << "\nInvalid Choice!";
        }

    } while(choice != 4);

    return 0;
}