// 4-3-26 Chapter 15 Smart E-Commerce Bill & Payment Sys
#include <iostream>
#include <string>
using namespace std;

//Base Class with overloaded Function for Calculating Bill's
class BillCalculator
{
	public:
		int calculateBill(int product_price, int shipping_charge)
		{
			return product_price + shipping_charge;
		}

		double calculateBill(double product_price, double tax_rate)
		{
			return product_price + (product_price * tax_rate);
		}

		double calculateBill(double product_price, double tax_rate, double discount)
		{
			return (product_price + (product_price * tax_rate)) - discount;
		}
};

//Parent Class for Payment Method Details
class PaymentMethod
{
	private:
		string customer_name;
		double amount;
		string transaction_id;

	public:
		void setPaymentDetails(string name, double amount, string trans_id)
		{
			customer_name = name;
			this->amount = amount;
			transaction_id = trans_id;
		}

		void displayPaymentDetails()
		{
			cout << "Customer Name: " << customer_name << endl;
			cout << "Transaction ID: " << transaction_id << endl;
			cout << "Amount: " << amount << endl;
		}

		//Pure Virtual function for Child Classes
		virtual void pay() = 0;
};

//Child Class for all UPI Payments only
class UPIPayment : public PaymentMethod
{
	private:
		string upi_id;

	public:
		void setUPIDetails(string upi_id)
		{
			this->upi_id = upi_id;
		}

		void pay()
		{
			cout << "Payment Method: UPI" << endl;
			cout << "UPI ID: " << upi_id << endl;
			cout << "UPI Payment Successful" << endl;
		}
};

//Child Class for all Card Payments only
class CardPayment : public PaymentMethod
{
	private:
		string bank_name;

	public:
		void setCardDetails(string name)
		{
			bank_name = name;
		}

		void pay()
		{
			cout << "Payment Method: Card" << endl;
			cout << "Bank Name: " << bank_name << endl;
			cout << "Card Payment successful" << endl;
		}
};

//Child Class for all Wallet Payments only
class WalletPayment : public PaymentMethod
{
	private:
		string wallet_name;

	public:
		void setWalletDetails(string name)
		{
			wallet_name = name;
		}

		void pay()
		{
			cout << "Payment Method: Wallet" << endl;
			cout << "Wallet Name: " << wallet_name << endl;
			cout << "Wallet Payment successful" << endl;
		}
};

int main()
{
	BillCalculator bill;
	string customer_name;
	string bank_name;
	string wallet_name;
	string payment_method;
	string upi_id;
	int product_price;
	int shipping_charge;
	double tax_rate;
	double discount;

	//Customer & Bill Details are inputed
	cout << "====== E-Commerce Bill & Payment System ======" << endl;
	cout << "Enter Customer Name: ";
	getline(cin, customer_name);

	cout << "Enter Product Price: ";
	cin >> product_price;

	cout << "Enter Shipping Charge: ";
	cin >> shipping_charge;

	cout << "Enter Tax Rate: ";
	cin >> tax_rate;

	cout << "Enter Discount: ";
	cin >> discount;
	cout << "==============================================" << endl;

	int total_bill = bill.calculateBill(product_price, shipping_charge);
	double total_bill_with_tax = bill.calculateBill((double)product_price, tax_rate);
	double final_total = bill.calculateBill((double)product_price, tax_rate, discount);

	//Bill Details are outputed
	cout << "================ BILL DETAILS ================" << endl;
	cout << "Total using product price and shipping charge: " << total_bill << endl;
	cout << "Total with tax rate added: " << total_bill_with_tax << endl;
	cout << "Final Total with discount added: " << final_total << endl;
	cin.ignore();
	cout << "Payment Method? (Wallet, Card, UPI): ";
	getline(cin, payment_method);
	cout << endl;
	cout << "==============================================" << endl;


	PaymentMethod* payment_pointer;
	UPIPayment upi_object;
	CardPayment card_object;
	WalletPayment wallet_object;

	//Varifies which method customer is paying with
	if (payment_method == "Wallet")
	{
		cout << "Enter Wallet Name: ";
		getline(cin, wallet_name);
		cout << "==============================================" << endl;

		wallet_object.setPaymentDetails(customer_name, final_total, "TXN1001");
		wallet_object.setWalletDetails(wallet_name);

		//Customer & Bill Details Outputed with Wallet Payment
		payment_pointer = &wallet_object;
		payment_pointer->displayPaymentDetails();
		payment_pointer->pay();
	}
	else if (payment_method == "UPI")
	{
		cout << "Enter UPI ID: ";
		getline(cin, upi_id);
		cout << "==============================================" << endl;

		upi_object.setPaymentDetails(customer_name, final_total, "TXN1001");
		upi_object.setUPIDetails(upi_id);

		//Customer & Bill Details Outputed with UPI Payment
		payment_pointer = &upi_object;
		payment_pointer->displayPaymentDetails();
		payment_pointer->pay();
	}
	else if (payment_method == "Card")
	{
		cout << "Enter Bank Name: ";
		getline(cin, bank_name);
		cout << "==============================================" << endl;
		card_object.setPaymentDetails(customer_name, final_total, "TXN1001");
		card_object.setCardDetails(bank_name);

		//Customer & Bill Details Outputed with Card Payment
		payment_pointer = &card_object;
		payment_pointer->displayPaymentDetails();
		payment_pointer->pay();
	}
	else
	{
		cout << "Invalid Input!" << endl;
	}
	
	return 0;
}