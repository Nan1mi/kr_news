#pragma once
#pragma execution_character_set("utf-8")
#include "News.h"
#include "NewsDatabase.h"
using namespace System;
using namespace System::Windows::Forms;
using namespace System::Drawing;
using namespace NewsSystem;

namespace NewsSystem {

    public ref class AddEditForm : public Form {
    private:
        News^ _news;
        NewsDatabase^ _db;

        Label^ lblDate;
        Label^ lblCategory;
        Label^ lblContent;
        Label^ lblSurname;
        Label^ lblName;
        Label^ lblPatronymic;
        DateTimePicker^ dtpDate;
        ComboBox^ cmbCategory;
        TextBox^ txtContent;
        TextBox^ txtSurname;
        TextBox^ txtName;
        TextBox^ txtPatronymic;
        Button^ btnSave;
        Button^ btnCancel;

        void InitializeComponent() {
            this->Text = (_news == nullptr)
                ? "Додати новину"
                : "Редагувати новину";
            this->Size = Drawing::Size(460, 460);
            this->FormBorderStyle =
                System::Windows::Forms::FormBorderStyle::FixedDialog;
            this->MaximizeBox = false;
            this->StartPosition = FormStartPosition::CenterParent;

            const int labelX = 20;
            const int fieldX = 140;
            const int fieldW = 290;
            const int rowH = 40;

            int y = 20;

            lblDate = gcnew Label();
            lblDate->Text = "Дата:";
            lblDate->Location = Point(labelX, y + 3);
            lblDate->Size = Drawing::Size(110, 24);
            this->Controls->Add(lblDate);

            dtpDate = gcnew DateTimePicker();
            dtpDate->Location = Point(fieldX, y);
            dtpDate->Size = Drawing::Size(fieldW, 24);
            dtpDate->Format = DateTimePickerFormat::Short;
            this->Controls->Add(dtpDate);

            y += rowH;

            lblCategory = gcnew Label();
            lblCategory->Text = "Категорія:";
            lblCategory->Location = Point(labelX, y + 3);
            lblCategory->Size = Drawing::Size(110, 24);
            this->Controls->Add(lblCategory);

            cmbCategory = gcnew ComboBox();
            cmbCategory->Location = Point(fieldX, y);
            cmbCategory->Size = Drawing::Size(fieldW, 24);
            cmbCategory->DropDownStyle = ComboBoxStyle::DropDownList;
            cmbCategory->Items->AddRange(gcnew array<Object^>{
                "Політика", "Економіка", "Спорт",
                    "Культура", "Наука", "Суспільство", "Інше"
            });
            this->Controls->Add(cmbCategory);

            y += rowH;

            lblContent = gcnew Label();
            lblContent->Text = "Зміст:";
            lblContent->Location = Point(labelX, y + 3);
            lblContent->Size = Drawing::Size(110, 24);
            this->Controls->Add(lblContent);

            txtContent = gcnew TextBox();
            txtContent->Location = Point(fieldX, y);
            txtContent->Size = Drawing::Size(fieldW, 105);
            txtContent->Multiline = true;
            txtContent->ScrollBars = ScrollBars::Vertical;
            this->Controls->Add(txtContent);

            y += 105 + 12;

            Label^ sep = gcnew Label();
            sep->Text = "── Журналіст ───────────────────────────────";
            sep->Location = Point(labelX, y);
            sep->Size = Drawing::Size(410, 20);
            sep->ForeColor = Color::Gray;
            this->Controls->Add(sep);

            y += 26;

            lblSurname = gcnew Label();
            lblSurname->Text = "Прізвище:";
            lblSurname->Location = Point(labelX, y + 3);
            lblSurname->Size = Drawing::Size(110, 24);
            this->Controls->Add(lblSurname);

            txtSurname = gcnew TextBox();
            txtSurname->Location = Point(fieldX, y);
            txtSurname->Size = Drawing::Size(fieldW, 24);
            this->Controls->Add(txtSurname);

            y += rowH;

            lblName = gcnew Label();
            lblName->Text = "Ім'я:";
            lblName->Location = Point(labelX, y + 3);
            lblName->Size = Drawing::Size(110, 24);
            this->Controls->Add(lblName);

            txtName = gcnew TextBox();
            txtName->Location = Point(fieldX, y);
            txtName->Size = Drawing::Size(fieldW, 24);
            this->Controls->Add(txtName);

            y += rowH;

            lblPatronymic = gcnew Label();
            lblPatronymic->Text = "По батькові:";
            lblPatronymic->Location = Point(labelX, y + 3);
            lblPatronymic->Size = Drawing::Size(110, 24);
            this->Controls->Add(lblPatronymic);

            txtPatronymic = gcnew TextBox();
            txtPatronymic->Location = Point(fieldX, y);
            txtPatronymic->Size = Drawing::Size(fieldW, 24);
            this->Controls->Add(txtPatronymic);

            y += rowH + 10;

            btnSave = gcnew Button();
            btnSave->Text = "Зберегти";
            btnSave->Location = Point(250, y);
            btnSave->Size = Drawing::Size(90, 30);
            btnSave->BackColor = Color::FromArgb(40, 120, 80);
            btnSave->ForeColor = Color::White;
            btnSave->FlatStyle = FlatStyle::Flat;
            btnSave->Click += gcnew EventHandler(this, &AddEditForm::btnSave_Click);
            this->Controls->Add(btnSave);

            btnCancel = gcnew Button();
            btnCancel->Text = "Скасувати";
            btnCancel->Location = Point(350, y);
            btnCancel->Size = Drawing::Size(90, 30);
            btnCancel->DialogResult =
                System::Windows::Forms::DialogResult::Cancel;
            this->Controls->Add(btnCancel);
            this->CancelButton = btnCancel;

            this->ClientSize = Drawing::Size(460, y + 60);
        }

    public:
        AddEditForm(News^ news, NewsDatabase^ db) {
            _news = news;
            _db = db;
            InitializeComponent();

            if (_news != nullptr) {
                dtpDate->Value = _news->Date;
                cmbCategory->Text = _news->Category;
                txtContent->Text = _news->Content;
                txtSurname->Text = _news->Surname;
                txtName->Text = _news->Name;
                txtPatronymic->Text = _news->Patronymic;
            }
            else {
                cmbCategory->SelectedIndex = 0;
            }
        }

        ~AddEditForm() {}

    private:
        void btnSave_Click(Object^ sender, EventArgs^ e) {
            if (cmbCategory->SelectedIndex < 0 ||
                String::IsNullOrWhiteSpace(txtContent->Text) ||
                String::IsNullOrWhiteSpace(txtSurname->Text) ||
                String::IsNullOrWhiteSpace(txtName->Text))
            {
                MessageBox::Show(
                    "Заповніть всі обов'язкові поля!\n"
                    "(Категорія, Зміст, Прізвище, Ім'я)",
                    "Перевірка даних",
                    MessageBoxButtons::OK, MessageBoxIcon::Warning);
                return;
            }

            if (_news == nullptr) {
                News^ n = gcnew News();
                n->Date = dtpDate->Value;
                n->Category = cmbCategory->Text;
                n->Content = txtContent->Text->Trim();
                n->SetJournalistData(
                    txtSurname->Text->Trim(),
                    txtName->Text->Trim(),
                    txtPatronymic->Text->Trim());
                _db->Add(n);
            }
            else {
                _db->EditContent(
                    _news->Id,
                    dtpDate->Value,
                    cmbCategory->Text,
                    txtContent->Text->Trim());
                _db->EditJournalist(
                    _news->Id,
                    txtSurname->Text->Trim(),
                    txtName->Text->Trim(),
                    txtPatronymic->Text->Trim());
            }

            this->DialogResult = System::Windows::Forms::DialogResult::OK;
            this->Close();
        }
    };
}
