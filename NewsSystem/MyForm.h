// MyForm.h
#pragma once
#pragma execution_character_set("utf-8")
#include "News.h"
#include "NewsDatabase.h"
#include "AddEditForm.h"
#include "ReportForm.h"

using namespace System;
using namespace System::Windows::Forms;
using namespace System::Drawing;
using namespace System::Collections::Generic;

namespace NewsSystem {

    public ref class MainForm : public Form {
    private:
        NewsDatabase^ _db;
        List<News^>^ _newsList;

        System::Windows::Forms::DataGridView^ dgv;
        System::Windows::Forms::Button^ btnAdd;
        System::Windows::Forms::Button^ btnEdit;
        System::Windows::Forms::Button^ btnDelete;
        System::Windows::Forms::Button^ btnFilter;
        System::Windows::Forms::Button^ btnReset;
        System::Windows::Forms::Button^ btnReport;
        System::Windows::Forms::DateTimePicker^ dtpFrom;
        System::Windows::Forms::DateTimePicker^ dtpTo;
        System::Windows::Forms::Label^ lblFrom;
        System::Windows::Forms::Label^ lblTo;
        System::Windows::Forms::Label^ lblTitle;
        System::Windows::Forms::Label^ lblCount;
        System::Windows::Forms::Panel^ filterPanel;

        void InitializeComponent(void) {
            System::Windows::Forms::DataGridViewCellStyle^ hdrStyle =
                (gcnew System::Windows::Forms::DataGridViewCellStyle());

            this->lblTitle = gcnew System::Windows::Forms::Label();
            this->lblFrom = gcnew System::Windows::Forms::Label();
            this->dtpFrom = gcnew System::Windows::Forms::DateTimePicker();
            this->lblTo = gcnew System::Windows::Forms::Label();
            this->dtpTo = gcnew System::Windows::Forms::DateTimePicker();
            this->btnFilter = gcnew System::Windows::Forms::Button();
            this->btnReset = gcnew System::Windows::Forms::Button();
            this->btnAdd = gcnew System::Windows::Forms::Button();
            this->btnEdit = gcnew System::Windows::Forms::Button();
            this->btnDelete = gcnew System::Windows::Forms::Button();
            this->dgv = gcnew System::Windows::Forms::DataGridView();
            this->lblCount = gcnew System::Windows::Forms::Label();
            this->btnReport = gcnew System::Windows::Forms::Button();
            this->filterPanel = gcnew System::Windows::Forms::Panel();

            ((System::ComponentModel::ISupportInitialize^)(this->dgv))->BeginInit();
            this->filterPanel->SuspendLayout();
            this->SuspendLayout();

            // ── lblTitle ──────────────────────────────────────────
            this->lblTitle->Font = (gcnew System::Drawing::Font(
                "Segoe UI", 15, System::Drawing::FontStyle::Bold));
            this->lblTitle->ForeColor = System::Drawing::Color::FromArgb(30, 80, 160);
            this->lblTitle->Location = System::Drawing::Point(20, 9);
            this->lblTitle->Size = System::Drawing::Size(300, 34);
            this->lblTitle->Text = "Реєстр новин";

            // ── lblFrom ───────────────────────────────────────────
            this->lblFrom->Location = System::Drawing::Point(15, 17);
            this->lblFrom->Size = System::Drawing::Size(25, 24);
            this->lblFrom->Text = "З:";

            // ── dtpFrom ───────────────────────────────────────────
            this->dtpFrom->Format = System::Windows::Forms::DateTimePickerFormat::Short;
            this->dtpFrom->Location = System::Drawing::Point(42, 14);
            this->dtpFrom->Size = System::Drawing::Size(160, 20);

            // ── lblTo ─────────────────────────────────────────────
            this->lblTo->Location = System::Drawing::Point(215, 17);
            this->lblTo->Size = System::Drawing::Size(30, 24);
            this->lblTo->Text = "До:";

            // ── dtpTo ─────────────────────────────────────────────
            this->dtpTo->Format = System::Windows::Forms::DateTimePickerFormat::Short;
            this->dtpTo->Location = System::Drawing::Point(250, 13);
            this->dtpTo->Size = System::Drawing::Size(160, 20);

            // ── btnFilter ─────────────────────────────────────────
            this->btnFilter->BackColor = System::Drawing::Color::FromArgb(30, 80, 160);
            this->btnFilter->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->btnFilter->ForeColor = System::Drawing::Color::White;
            this->btnFilter->Location = System::Drawing::Point(425, 7);
            this->btnFilter->Size = System::Drawing::Size(95, 28);
            this->btnFilter->Text = "Фільтр";
            this->btnFilter->UseVisualStyleBackColor = false;
            this->btnFilter->Click += gcnew System::EventHandler(
                this, &MainForm::btnFilter_Click);

            // ── btnReset ──────────────────────────────────────────
            this->btnReset->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->btnReset->Location = System::Drawing::Point(526, 7);
            this->btnReset->Size = System::Drawing::Size(95, 28);
            this->btnReset->Text = "Скинути";
            this->btnReset->Click += gcnew System::EventHandler(
                this, &MainForm::btnReset_Click);

            // ── btnAdd ────────────────────────────────────────────
            this->btnAdd->BackColor = System::Drawing::Color::FromArgb(40, 120, 70);
            this->btnAdd->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->btnAdd->ForeColor = System::Drawing::Color::White;
            this->btnAdd->Location = System::Drawing::Point(635, 8);
            this->btnAdd->Size = System::Drawing::Size(90, 28);
            this->btnAdd->Text = "+ Додати";
            this->btnAdd->UseVisualStyleBackColor = false;
            this->btnAdd->Click += gcnew System::EventHandler(
                this, &MainForm::btnAdd_Click);

            // ── btnEdit ───────────────────────────────────────────
            this->btnEdit->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->btnEdit->Location = System::Drawing::Point(730, 8);
            this->btnEdit->Size = System::Drawing::Size(100, 28);
            this->btnEdit->Text = "Редагувати";
            this->btnEdit->Click += gcnew System::EventHandler(
                this, &MainForm::btnEdit_Click);

            // ── btnDelete ─────────────────────────────────────────
            this->btnDelete->BackColor = System::Drawing::Color::FromArgb(180, 50, 50);
            this->btnDelete->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->btnDelete->ForeColor = System::Drawing::Color::White;
            this->btnDelete->Location = System::Drawing::Point(836, 8);
            this->btnDelete->Size = System::Drawing::Size(100, 28);
            this->btnDelete->Text = "Видалити";
            this->btnDelete->UseVisualStyleBackColor = false;
            this->btnDelete->Click += gcnew System::EventHandler(
                this, &MainForm::btnDelete_Click);

            // ── dgv ───────────────────────────────────────────────
            this->dgv->AllowUserToAddRows = false;
            this->dgv->AllowUserToDeleteRows = false;
            this->dgv->AutoSizeColumnsMode =
                System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
            this->dgv->BackgroundColor = System::Drawing::Color::White;
            this->dgv->BorderStyle = System::Windows::Forms::BorderStyle::None;

            hdrStyle->BackColor = System::Drawing::Color::FromArgb(30, 80, 160);
            hdrStyle->ForeColor = System::Drawing::Color::White;
            hdrStyle->WrapMode = System::Windows::Forms::DataGridViewTriState::True;
            this->dgv->ColumnHeadersDefaultCellStyle = hdrStyle;
            this->dgv->ColumnHeadersHeight = 30;
            this->dgv->Location = System::Drawing::Point(20, 100);
            this->dgv->ReadOnly = true;
            this->dgv->RowHeadersVisible = false;
            this->dgv->SelectionMode =
                System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
            this->dgv->MultiSelect = false;
            this->dgv->Size = System::Drawing::Size(905, 430);
            this->dgv->AlternatingRowsDefaultCellStyle->BackColor =
                System::Drawing::Color::FromArgb(245, 248, 255);

            // ── lblCount ──────────────────────────────────────────
            this->lblCount->ForeColor = System::Drawing::Color::Gray;
            this->lblCount->Location = System::Drawing::Point(200, 545);
            this->lblCount->Size = System::Drawing::Size(300, 22);

            // ── btnReport ─────────────────────────────────────────
            this->btnReport->BackColor = System::Drawing::Color::FromArgb(90, 60, 130);
            this->btnReport->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->btnReport->ForeColor = System::Drawing::Color::White;
            this->btnReport->Location = System::Drawing::Point(20, 540);
            this->btnReport->Size = System::Drawing::Size(170, 30);
            this->btnReport->Text = "Сформувати звіт";
            this->btnReport->UseVisualStyleBackColor = false;
            this->btnReport->Click += gcnew System::EventHandler(
                this, &MainForm::btnReport_Click);

            // ── filterPanel ───────────────────────────────────────
            this->filterPanel->BackColor = System::Drawing::Color::FromArgb(240, 244, 255);
            this->filterPanel->Controls->Add(this->lblFrom);
            this->filterPanel->Controls->Add(this->dtpFrom);
            this->filterPanel->Controls->Add(this->lblTo);
            this->filterPanel->Controls->Add(this->dtpTo);
            this->filterPanel->Controls->Add(this->btnFilter);
            this->filterPanel->Controls->Add(this->btnReset);
            this->filterPanel->Controls->Add(this->btnAdd);
            this->filterPanel->Controls->Add(this->btnEdit);
            this->filterPanel->Controls->Add(this->btnDelete);
            this->filterPanel->Location = System::Drawing::Point(0, 50);
            this->filterPanel->Size = System::Drawing::Size(950, 44);

            // ── MainForm ──────────────────────────────────────────
            this->ClientSize = System::Drawing::Size(951, 580);
            this->MinimumSize = System::Drawing::Size(800, 500);
            this->Text = "Система реєстрації новин";
            this->StartPosition =
                System::Windows::Forms::FormStartPosition::CenterScreen;
            this->Controls->Add(this->lblTitle);
            this->Controls->Add(this->filterPanel);
            this->Controls->Add(this->dgv);
            this->Controls->Add(this->btnReport);
            this->Controls->Add(this->lblCount);
            this->Load += gcnew System::EventHandler(this, &MainForm::MainForm_Load);

            ((System::ComponentModel::ISupportInitialize^)(this->dgv))->EndInit();
            this->filterPanel->ResumeLayout(false);
            this->ResumeLayout(false);
        }

    public:
        MainForm() {
            _db = gcnew NewsDatabase();
            InitializeComponent();

            this->filterPanel->Anchor =
                AnchorStyles::Top | AnchorStyles::Left | AnchorStyles::Right;
            this->dgv->Anchor =
                AnchorStyles::Top | AnchorStyles::Bottom |
                AnchorStyles::Left | AnchorStyles::Right;
            this->lblCount->Anchor = AnchorStyles::Bottom | AnchorStyles::Left;
            this->btnReport->Anchor = AnchorStyles::Bottom | AnchorStyles::Left;

            dtpFrom->Value = DateTime::Today.AddMonths(-1);
            dtpTo->Value = DateTime::Today;

            AddColumn("ID", "ID", 5);
            AddColumn("Date", "Дата", 10);
            AddColumn("Category", "Категорія", 14);
            AddColumn("Content", "Зміст", 46);
            AddColumn("Journalist", "Журналіст", 25);
        }

        ~MainForm() {}

    private:
        void AddColumn(String^ name, String^ header, int w) {
            DataGridViewTextBoxColumn^ col = gcnew DataGridViewTextBoxColumn();
            col->Name = name;
            col->HeaderText = header;
            col->FillWeight = (float)w;
            dgv->Columns->Add(col);
        }

        void MainForm_Load(Object^ sender, EventArgs^ e) {
            LoadGrid(_db->LoadAll());
        }

        void LoadGrid(List<News^>^ list) {
            _newsList = list;
            dgv->Rows->Clear();
            for each (News ^ n in list) {
                String^ preview = n->Content->Length > 70
                    ? n->Content->Substring(0, 70) + "..."
                    : n->Content;
                dgv->Rows->Add(
                    n->Id,
                    n->Date.ToString("dd.MM.yyyy"),
                    n->Category,
                    preview,
                    n->GetFullName());
            }
            lblCount->Text = "Записів: " + list->Count.ToString();
        }

        News^ GetSelectedNews() {
            if (dgv->SelectedRows->Count == 0) return nullptr;
            int id = Convert::ToInt32(
                dgv->SelectedRows[0]->Cells["ID"]->Value);
            for each (News ^ n in _newsList)
                if (n->Id == id) return n;
            return nullptr;
        }

        void btnAdd_Click(Object^ sender, EventArgs^ e) {
            AddEditForm^ f = gcnew AddEditForm(nullptr, _db);
            if (f->ShowDialog(this) == System::Windows::Forms::DialogResult::OK)
                LoadGrid(_db->LoadAll());
        }

        void btnEdit_Click(Object^ sender, EventArgs^ e) {
            News^ n = GetSelectedNews();
            if (n == nullptr) {
                MessageBox::Show(
                    "Оберіть новину для редагування.",
                    "Увага", MessageBoxButtons::OK, MessageBoxIcon::Warning);
                return;
            }
            AddEditForm^ f = gcnew AddEditForm(n, _db);
            if (f->ShowDialog(this) == System::Windows::Forms::DialogResult::OK)
                LoadGrid(_db->LoadAll());
        }

        void btnDelete_Click(Object^ sender, EventArgs^ e) {
            News^ n = GetSelectedNews();
            if (n == nullptr) {
                MessageBox::Show(
                    "Оберіть новину для видалення.",
                    "Увага", MessageBoxButtons::OK, MessageBoxIcon::Warning);
                return;
            }
            String^ msg = "Видалити новину '" +
                n->Category + " | " +
                n->Date.ToString("dd.MM.yyyy") + "'?";
            if (MessageBox::Show(msg, "Підтвердження",
                MessageBoxButtons::YesNo, MessageBoxIcon::Question) ==
                System::Windows::Forms::DialogResult::Yes)
            {
                _db->Delete(n->Id);
                LoadGrid(_db->LoadAll());
            }
        }

        void btnFilter_Click(Object^ sender, EventArgs^ e) {
            if (dtpFrom->Value.Date > dtpTo->Value.Date) {
                MessageBox::Show(
                    "Дата 'З' не може бути пізніше дати 'До'!",
                    "Перевірка", MessageBoxButtons::OK, MessageBoxIcon::Warning);
                return;
            }
            LoadGrid(_db->GetByPeriod(
                dtpFrom->Value.Date, dtpTo->Value.Date));
        }

        void btnReset_Click(Object^ sender, EventArgs^ e) {
            dtpFrom->Value = DateTime::Today.AddMonths(-1);
            dtpTo->Value = DateTime::Today;
            LoadGrid(_db->LoadAll());
        }

        void btnReport_Click(Object^ sender, EventArgs^ e) {
            ReportForm^ f = gcnew ReportForm(_db);
            f->ShowDialog(this);
        }
    };
}
