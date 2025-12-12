#include <iostream>
#include <string>
using namespace std;

#define MAX_ITEMS 50
#define MAX_BOOKS 20
#define MAX_DVDS 20
#define MAX_MAGS 20

class LibraryItem
{
private:
    string title;
    string author;
    string dueDate;

public:
    string getTitle()
    {
        return title;
    }
    string getAuthor()
    {
        return author;
    }
    string getDueDate()
    {
        return dueDate;
    }

    void setTitle(string t)
    {
        title = t;
    }
    void setAuthor(string a)
    {
        author = a;
    }
    void setDueDate(string d)
    {
        dueDate = d;
    }

    virtual void checkOut() = 0;
    virtual void returnItem() = 0;
    virtual void displayDetails() = 0;

    virtual ~LibraryItem() {}
};

class Book : public LibraryItem
{
private:
    string isbn;

public:
    Book() {} 

    void create(string title, string author, string isbn)
    {
        if (isbn.length() != 13)
        {
            cout << "Invalid ISBN! Setting default.\n";
            isbn = "0000000000000";
        }
        setTitle(title);
        setAuthor(author);
        this->isbn = isbn;
        setDueDate("Not Checked Out");
    }

    void checkOut()
    {
        string d;
        cout << "Enter due date for Book: ";
        cin >> d;
        setDueDate(d);
        cout << "Book checked out.\n";
    }

    void returnItem()
    {
        setDueDate("Not Checked Out");
        cout << "Book returned.\n";
    }

    void displayDetails()
    {
        cout << "\n--- Book ---\n";
        cout << "Title: " << getTitle() << endl;
        cout << "Author: " << getAuthor() << endl;
        cout << "ISBN: " << isbn << endl;
        cout << "Due Date: " << getDueDate() << endl;
    }
};


class DVD : public LibraryItem
{
private:
    int duration;

public:
    DVD() {}

    void create(string title, string author, int duration)
    {
        if (duration <= 0)
        {
            cout << "Invalid duration! Setting default = 1 min.\n";
            duration = 1;
        }
        setTitle(title);
        setAuthor(author);
        this->duration = duration;
        setDueDate("Not Checked Out");
    }

    void checkOut()
    {
        string d;
        cout << "Enter due date for DVD: ";
        cin >> d;
        setDueDate(d);
        cout << "DVD checked out.\n";
    }

    void returnItem()
    {
        setDueDate("Not Checked Out");
        cout << "DVD returned.\n";
    }

    void displayDetails()
    {
        cout << "\n--- DVD ---\n";
        cout << "Title: " << getTitle() << endl;
        cout << "Director: " << getAuthor() << endl;
        cout << "Duration: " << duration << " minutes\n";
        cout << "Due Date: " << getDueDate() << endl;
    }
};


class Magazine : public LibraryItem
{
private:
    int issue;

public:
    Magazine() {}

    void create(string title, string author, int issue)
    {
        if (issue <= 0)
        {
            cout << "Invalid issue! Setting issue = 1.\n";
            issue = 1;
        }
        setTitle(title);
        setAuthor(author);
        this->issue = issue;
        setDueDate("Not Checked Out");
    }

    void checkOut()
    {
        string d;
        cout << "Enter due date for Magazine: ";
        cin >> d;
        setDueDate(d);
        cout << "Magazine checked out.\n";
    }

    void returnItem()
    {
        setDueDate("Not Checked Out");
        cout << "Magazine returned.\n";
    }

    void displayDetails()
    {
        cout << "\n--- Magazine ---\n";
        cout << "Title: " << getTitle() << endl;
        cout << "Publisher: " << getAuthor() << endl;
        cout << "Issue #: " << issue << endl;
        cout << "Due Date: " << getDueDate() << endl;
    }
};

int main()
{
    LibraryItem *items[MAX_ITEMS];
    int itemCount = 0;

    Book books[MAX_BOOKS];
    DVD dvds[MAX_DVDS];
    Magazine mags[MAX_MAGS];

    int bookCount = 0, dvdCount = 0, magCount = 0;

    int choice;

    do
    {
        cout << "\n===== Library Menu =====\n";
        cout << "1. Add Book\n";
        cout << "2. Add DVD\n";
        cout << "3. Add Magazine\n";
        cout << "4. Display All Items\n";
        cout << "5. Check Out Item\n";
        cout << "6. Return Item\n";
        cout << "7. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
        {
            string t, a, isbn;
            cout << "Enter title: ";
            cin >> t;
            cout << "Enter author: ";
            cin >> a;
            cout << "Enter ISBN: ";
            cin >> isbn;

            books[bookCount].create(t, a, isbn);
            items[itemCount++] = &books[bookCount];
            bookCount++;
            cout << "Book added.\n";
            break;
        }

        case 2:
        {
            string t, a;
            int dur;
            cout << "Enter title: ";
            cin >> t;
            cout << "Enter director: ";
            cin >> a;
            cout << "Enter duration: ";
            cin >> dur;

            dvds[dvdCount].create(t, a, dur);
            items[itemCount++] = &dvds[dvdCount];
            dvdCount++;
            cout << "DVD added.\n";
            break;
        }

        case 3:
        {
            string t, a;
            int issue;
            cout << "Enter title: ";
            cin >> t;
            cout << "Enter publisher: ";
            cin >> a;
            cout << "Enter issue number: ";
            cin >> issue;

            mags[magCount].create(t, a, issue);
            items[itemCount++] = &mags[magCount];
            magCount++;
            cout << "Magazine added.\n";
            break;
        }

        case 4:
            for (int i = 0; i < itemCount; i++)
            {
                items[i]->displayDetails();
            }
            break;

        case 5:
        {
            int index;
            cout << "Enter index to check out: ";
            cin >> index;
            if (index >= 0 && index < itemCount)
            {
                items[index]->checkOut();
            }
            else
            {
                cout << "Invalid index!\n";
            }
            break;
        }

        case 6:
        {
            int index;
            cout << "Enter index to return: ";
            cin >> index;
            if (index >= 0 && index < itemCount)
            {
                items[index]->returnItem();
            }
            else
            {
                cout << "Invalid index!\n";
            }
            break;
        }

        case 7:
            cout << "Exiting program...\n";
            break;

        default:
            cout << "Invalid choice!\n";
        }

    } while (choice != 7);

    return 0;
}
