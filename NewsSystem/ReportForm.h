#pragma once
#pragma execution_character_set("utf-8")
#include "News.h"
#include "NewsDatabase.h"
using namespace System;
using namespace System::Windows::Forms;
using namespace System::Drawing;
using namespace System::Collections::Generic;
using namespace System::IO;
using namespace NewsSystem;

namespace NewsSystem {

    public ref class ReportForm : public Form {
    private:
        NewsDatabase^ _db;
        DateTimePicker^ dtpFrom;
        DateTimePicker^ dtpTo;
        Button^ btnGenerate;
        Button^ btnSave;
        Button^ btnClose;
        TextBox^ txtReport;
        Label^ lblFrom;
        Label^ lblTo;
        Label^ lblTitle;
        String^ _lastReport;

        void InitializeComponent() {
            this->Text = "Звіт по новинах";
            this->Size = Drawing::Size(650, 560);
            this->StartPosition = FormStartPosition::CenterParent;
            this->MinimumSize = Drawing::Size(500, 450);

            lblTitle = gcnew Label();
            lblTitle->Text = "Формування звіту";
            lblTitle->Font = gcnew Drawing::Font("Segoe UI", 12, FontStyle::Bold);
            lblTitle->Location = Point(20, 10);
            lblTitle->Size = Drawing::Size(300, 28);
            lblTitle->ForeColor = Color::FromArgb(30, 80, 160);

            lblFrom = gcnew Label();
            lblFrom->Text = "З:";
            lblFrom->Location = Point(20, 50);
            lblFrom->Size = Drawing::Size(30, 24);

            dtpFrom = gcnew DateTimePicker();
            dtpFrom->Location = Point(55, 46);
            dtpFrom->Size = Drawing::Size(180, 24);
            dtpFrom->Format = DateTimePickerFormat::Short;
            dtpFrom->Value = DateTime::Today.AddMonths(-1);

            lblTo = gcnew Label();
            lblTo->Text = "До:";
            lblTo->Location = Point(250, 50);
            lblTo->Size = Drawing::Size(30, 24);

            dtpTo = gcnew DateTimePicker();
            dtpTo->Location = Point(285, 46);
            dtpTo->Size = Drawing::Size(180, 24);
            dtpTo->Format = DateTimePickerFormat::Short;
            dtpTo->Value = DateTime::Today;

            btnGenerate = gcnew Button();
            btnGenerate->Text = "Сформувати";
            btnGenerate->Location = Point(480, 44);
            btnGenerate->Size = Drawing::Size(140, 28);
            btnGenerate->BackColor = Color::FromArgb(30, 80, 160);
            btnGenerate->ForeColor = Color::White;
            btnGenerate->FlatStyle = FlatStyle::Flat;
            btnGenerate->Click += gcnew EventHandler(
                this, &ReportForm::btnGenerate_Click);

            txtReport = gcnew TextBox();
            txtReport->Location = Point(20, 86);
            txtReport->Size = Drawing::Size(600, 400);
            txtReport->Anchor = AnchorStyles::Top | AnchorStyles::Bottom
                | AnchorStyles::Left | AnchorStyles::Right;
            txtReport->Multiline = true;
            txtReport->ReadOnly = true;
            txtReport->ScrollBars = ScrollBars::Vertical;
            txtReport->Font = gcnew Drawing::Font("Courier New", 9);
            txtReport->BackColor = Color::White;

            btnSave = gcnew Button();
            btnSave->Text = "Зберегти .txt";
            btnSave->Location = Point(20, 496);
            btnSave->Size = Drawing::Size(130, 30);
            btnSave->Anchor = AnchorStyles::Bottom | AnchorStyles::Left;
            btnSave->Click += gcnew EventHandler(
                this, &ReportForm::btnSave_Click);

            btnClose = gcnew Button();
            btnClose->Text = "Закрити";
            btnClose->Location = Point(520, 496);
            btnClose->Size = Drawing::Size(100, 30);
            btnClose->Anchor = AnchorStyles::Bottom | AnchorStyles::Right;
            btnClose->DialogResult = System::Windows::Forms::DialogResult::Cancel;

            this->Controls->Add(lblTitle);
            this->Controls->Add(lblFrom);
            this->Controls->Add(dtpFrom);
            this->Controls->Add(lblTo);
            this->Controls->Add(dtpTo);
            this->Controls->Add(btnGenerate);
            this->Controls->Add(txtReport);
            this->Controls->Add(btnSave);
            this->Controls->Add(btnClose);
            this->CancelButton = btnClose;
        }

    public:
        ReportForm(NewsDatabase^ db) {
            _db = db;
            _lastReport = nullptr;
            InitializeComponent();
        }

        ~ReportForm() {}

    private:
        String^ MakeBar(int value, int maxVal, int width) {
            if (maxVal == 0) return "";
            int filled = (int)Math::Round((double)value / maxVal * width);
            String^ bar = "";
            for (int i = 0; i < filled; i++)  bar += "="; 
            for (int i = filled; i < width; i++) bar += "-"; 
            return bar;
        }

        void btnGenerate_Click(Object^ sender, EventArgs^ e) {
            DateTime from = dtpFrom->Value.Date;
            DateTime to = dtpTo->Value.Date;

            if (from > to) {
                MessageBox::Show(
                    "Дата 'З' не може бути пізніше дати 'До'!",
                    "Перевірка", MessageBoxButtons::OK, MessageBoxIcon::Warning);
                return;
            }

            List<News^>^ list = _db->GetByPeriod(from, to);

            if (list->Count == 0) {
                txtReport->Text = "  За вказаний період новин не знайдено.";
                _lastReport = txtReport->Text;
                return;
            }

            Dictionary<String^, int>^ cats = gcnew Dictionary<String^, int>();
            Dictionary<String^, int>^ jours = gcnew Dictionary<String^, int>();

            for each (News ^ n in list) {
                if (!cats->ContainsKey(n->Category)) cats[n->Category] = 0;
                cats[n->Category]++;

                String^ fio = n->GetFullName();
                if (!jours->ContainsKey(fio)) jours[fio] = 0;
                jours[fio]++;
            }

            String^ topJour = "";
            String^ topCat = "";
            int     topCount = 0;
            int     topCatN = 0;

            for each (KeyValuePair<String^, int> kv in jours)
                if (kv.Value > topCount) { topCount = kv.Value; topJour = kv.Key; }

            for each (KeyValuePair<String^, int> kv in cats)
                if (kv.Value > topCatN) { topCatN = kv.Value; topCat = kv.Key; }

            String^ sep = "═══════════════════════════════════════════\r\n";
            String^ sep2 = "───────────────────────────────────────────\r\n";
            String^ rep = "";

            rep += sep;
            rep += "           З В І Т   П О   Н О В И Н А Х\r\n";
            rep += sep;
            rep += String::Format("  Період : {0:dd.MM.yyyy} — {1:dd.MM.yyyy}\r\n",
                from, to);
            rep += String::Format("  Звіт сформовано : {0:dd.MM.yyyy HH:mm}\r\n",
                DateTime::Now);
            rep += sep2;
            rep += String::Format("  Всього новин за період  : {0}\r\n",
                list->Count);
            rep += String::Format("  Найпопулярніша категорія: {0} ({1} новин)\r\n",
                topCat, topCatN);
            rep += sep2;

            rep += "\r\n  РОЗПОДІЛ ЗА КАТЕГОРІЯМИ:\r\n";
            for each(KeyValuePair<String^, int> kv in cats) {
                rep += String::Format("  {0,-15} {1} шт. ({2}%)\r\n",
                    kv.Key, kv.Value,
                    (int)Math::Round((double)kv.Value / list->Count * 100));
            }

            rep += "\r\n  АКТИВНІСТЬ ЖУРНАЛІСТІВ:\r\n";
            for each(KeyValuePair<String^, int> kv in jours) {
                rep += String::Format("  {0,-28} {1} публ.\r\n",
                    kv.Key, kv.Value);
            }

            rep += "\r\n";
            rep += sep;
            rep += String::Format(
                "  ★  Найактивніший журналіст:\r\n"
                "     {0}  ({1} публікацій)\r\n",
                topJour, topCount);
            rep += sep;

            rep += "\r\n  СПИСОК НОВИН:\r\n";
            rep += sep2;
            int num = 1;
            for each (News ^ n in list) {
                String^ preview = n->Content->Length > 50
                    ? n->Content->Substring(0, 50) + "..."
                    : n->Content;
                rep += String::Format(
                    "  {0,3}. [{1:dd.MM.yyyy}]  {2}\r\n"
                    "       Категорія : {3}\r\n"
                    "       Журналіст : {4}\r\n",
                    num++,
                    n->Date,
                    preview,
                    n->Category,
                    n->GetFullName());
                rep += sep2;
            }

            _lastReport = rep;
            txtReport->Text = rep;
            txtReport->SelectionStart = 0;
            txtReport->ScrollToCaret();
        }

        void btnSave_Click(Object^ sender, EventArgs^ e) {
            if (String::IsNullOrEmpty(_lastReport)) {
                MessageBox::Show("Спочатку сформуйте звіт.",
                    "Увага", MessageBoxButtons::OK, MessageBoxIcon::Warning);
                return;
            }
            SaveFileDialog^ dlg = gcnew SaveFileDialog();
            dlg->Filter = "Текстовий файл|*.txt";
            dlg->FileName = "Звіт_новини_" +
                DateTime::Today.ToString("dd-MM-yyyy");
            if (dlg->ShowDialog() == System::Windows::Forms::DialogResult::OK)
                File::WriteAllText(dlg->FileName, _lastReport,
                    System::Text::Encoding::UTF8);
        }
    };
}
