#pragma once
#include <fstream>
#include <string>
#include <vector>
#include <msclr/marshal_cppstd.h>

struct Student
{
    std::string prizv;
    std::string name;
    int kurs;
    std::string grupa;
    int yearBirth;
};

namespace Project1 {

    using namespace System;
    using namespace System::Windows::Forms;
    using namespace msclr::interop;

    public ref class MyForm : public Form
    {
    public:
        MyForm(void)
        {
            InitializeComponent();
        }

    protected:
        ~MyForm()
        {
            if (components) delete components;
        }

    private:
        System::ComponentModel::Container^ components;
        Button^ button1;
        TextBox^ textBox1;

        void InitializeComponent(void)
        {
            this->button1 = gcnew Button();
            this->textBox1 = gcnew TextBox();

            this->SuspendLayout();

            // Button
            this->button1->Location = System::Drawing::Point(20, 20);
            this->button1->Size = System::Drawing::Size(180, 30);
            this->button1->Text = "Знайти найстаршого";
            this->button1->Click += gcnew System::EventHandler(this, &MyForm::button1_Click);

            // TextBox
            this->textBox1->Location = System::Drawing::Point(20, 70);
            this->textBox1->Size = System::Drawing::Size(420, 220);
            this->textBox1->Multiline = true;
            this->textBox1->ScrollBars = ScrollBars::Vertical;

            // Form
            this->ClientSize = System::Drawing::Size(470, 320);
            this->Controls->Add(this->button1);
            this->Controls->Add(this->textBox1);
            this->Text = "Лабораторна 10";

            this->ResumeLayout(false);
            this->PerformLayout();
        }

        void button1_Click(System::Object^ sender, System::EventArgs^ e)
        {
            std::ifstream Fin("file.txt");
            if (!Fin.is_open())
            {
                MessageBox::Show("Не вдалося відкрити файл file.txt", "Помилка");
                return;
            }

            std::vector<Student> students;
            Student s;
            while (Fin >> s.prizv >> s.name >> s.kurs >> s.grupa >> s.yearBirth)
                students.push_back(s);

            Fin.close();

            if (students.empty())
            {
                MessageBox::Show("Файл порожній або містить неправильні дані", "Помилка");
                return;
            }

            // Знайти найстаршого
            int oldestIndex = 0;
            for (int i = 1; i < (int)students.size(); i++)
                if (students[i].yearBirth < students[oldestIndex].yearBirth)
                    oldestIndex = i;

            // Вивід у TextBox
            textBox1->Clear();
            textBox1->AppendText("Найстарший студент:\r\n");
            textBox1->AppendText("Прізвище: " + marshal_as<String^>(students[oldestIndex].prizv) + "\r\n");
            textBox1->AppendText("Ім'я: " + marshal_as<String^>(students[oldestIndex].name) + "\r\n");
            textBox1->AppendText("Курс: " + students[oldestIndex].kurs.ToString() + "\r\n");
            textBox1->AppendText("Група: " + marshal_as<String^>(students[oldestIndex].grupa) + "\r\n");
            textBox1->AppendText("Рік народження: " + students[oldestIndex].yearBirth.ToString() + "\r\n");
        }
    };
}