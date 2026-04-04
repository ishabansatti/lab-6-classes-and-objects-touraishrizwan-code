#include <iostream>
#include <string>
using namespace std;
struct PublisherInfo {
    string name;
    int year;
};
class Book {
private:
    string title;
    string author;
    double price;
    PublisherInfo publisher;
    bool hasPublisher;
    bool available;
    static int totalBooks;
public:
    Book() : title("Unknown"), author("Unknown"), price(0), hasPublisher(false), available(true) {
        totalBooks++;
    }
    Book(string t, string a, double p) : title(t), author(a), available(true), hasPublisher(false) {
        if (p > 0) price = p;
        else {
            cout << "Invalid price! Price must be greater than 0." << endl;
            price = 0;
        }
        totalBooks++;
    }
    Book(string t, string a, double p, PublisherInfo pub) : title(t), author(a), available(true), publisher(pub), hasPublisher(true) {
        if (p > 0) price = p;
        else {
            cout << "Invalid price! Price must be greater than 0." << endl;
            price = 0;
        }
        totalBooks++;
    }
    void setPrice(double p) {
        if (p <= 0) {
            cout << "Invalid price! Price must be greater than 0." << endl;
        } else {
            price = p;
        }
    }
    string getTitle() const { return title; }
    string getAuthor() const { return author; }
    double getPrice() const { return price; }
    bool isAvailable() const { return available; }
    void checkOut() {
        if (!available) {
            cout << "Error: '" << title << "' is not available." << endl;
        } else {
            available = false;
            cout << "'" << title << "' checked out successfully." << endl;
        }
    }
    void returnBook() {
        available = true;
        cout << "'" << title << "' has been returned." << endl;
    }
    void display() const {
        cout << "Title: " << title << " | Author: " << author << " | Price: " << price;
        if (hasPublisher)
            cout << " | Publisher: " << publisher.name << " (" << publisher.year << ")";
        else
            cout << " | No publisher info";
        cout << " | Available: " << (available ? "Yes" : "No") << endl;
    }
    static void showTotal() {
        cout << "Total books in system: " << totalBooks << endl;
    }
};
int Book::totalBooks = 0;
Book cheapest(Book a, Book b) {
    if (a.getPrice() <= b.getPrice())
        return a;
    else
        return b;
}
int main() {
    PublisherInfo pub1 = {"Pearson", 2008};
    PublisherInfo pub2 = {"Addison", 1999};
    Book book1("Clean Code", "Robert Martin", 2500, pub1);
    Book book2("The Pragmatic", "Hunt & Thomas", 3200, pub2);
    Book book3("Design Patterns", "GoF", 4000);
    book3.setPrice(-500);
    cout << "--- All Books ---" << endl;
    book1.display();
    book2.display();
    book3.display();
    book1.checkOut();
    book1.checkOut();
    book1.returnBook();
    book1.checkOut();
    Book cheap = cheapest(book1, book2);
    cout << "Cheapest book:" << endl;
    cheap.display();
    Book::showTotal();
    return 0;
}