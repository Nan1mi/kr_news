#pragma once
#pragma execution_character_set("utf-8")
#include "News.h"
#using <System.Data.dll>
#using <System.Windows.Forms.dll>

using namespace System;
using namespace System::Data;
using namespace System::Data::OleDb;
using namespace System::Collections::Generic;
using namespace System::Windows::Forms;
using namespace System::IO;
using namespace System::Runtime::InteropServices;

namespace NewsSystem {

    public ref class NewsDatabase {
    private:
        String^ _connStr;
        String^ _dbPath;

        OleDbConnection^ GetConn() {
            return gcnew OleDbConnection(_connStr);
        }

        bool CreateAccessFile(String^ path) {
            try {
                Type^ catType = Type::GetTypeFromProgID("ADOX.Catalog");
                if (catType == nullptr) {
                    MessageBox::Show(
                        "Помилка ініціалізації ADOX",
                        "Помилка", MessageBoxButtons::OK, MessageBoxIcon::Error);
                    return false;
                }
                Object^ cat = Activator::CreateInstance(catType);
                String^ createStr =
                    "Provider=Microsoft.ACE.OLEDB.12.0;Data Source=" + path + ";";

                catType->InvokeMember(
                    "Create",
                    System::Reflection::BindingFlags::InvokeMethod,
                    nullptr, cat,
                    gcnew array<Object^>{ createStr });

                Marshal::ReleaseComObject(cat);
                return true;
            }
            catch (Exception^ ex) {
                MessageBox::Show(
                    "Не вдалося автоматично створити файл бази даних:\n" + ex->Message,
                    "Помилка", MessageBoxButtons::OK, MessageBoxIcon::Error);
                return false;
            }
        }

        void EnsureTableExists() {
            OleDbConnection^ conn = GetConn();
            try {
                conn->Open();

                DataTable^ schema = conn->GetOleDbSchemaTable(
                    OleDbSchemaGuid::Tables,
                    gcnew array<Object^>{ nullptr, nullptr, nullptr, "TABLE" });

                bool exists = false;
                for each(DataRow ^ row in schema->Rows) {
                    if (row["TABLE_NAME"]->ToString() == "Новини") {
                        exists = true;
                        break;
                    }
                }

                if (!exists) {
                    OleDbCommand^ cmd = gcnew OleDbCommand(
                        "CREATE TABLE [Новини] ("
                        "[ID] AUTOINCREMENT CONSTRAINT PK_ID PRIMARY KEY, "
                        "[Дата] DATETIME, "
                        "[Категорія] TEXT(100), "
                        "[Зміст] MEMO, "
                        "[Прізвище] TEXT(100), "
                        "[Ім'я] TEXT(100), "
                        "[ПоБатькові] TEXT(100))",
                        conn);
                    cmd->ExecuteNonQuery();
                }
            }
            catch (Exception^ ex) {
                MessageBox::Show(
                    "Помилка створення таблиці:\n" + ex->Message,
                    "Помилка", MessageBoxButtons::OK, MessageBoxIcon::Error);
            }
            finally { conn->Close(); }
        }

    public:
        NewsDatabase() {
            String^ dbPath = "C:\\Users\\malyt\\source\\repos\\NewsSystem\\NewsSystem\\NewsDB.accdb";

            if (!File::Exists(dbPath)) {
                MessageBox::Show(
                    "Файл бази даних не знайдено за вказаним шляхом:\n" + dbPath,
                    "Увага",
                    MessageBoxButtons::OK, MessageBoxIcon::Warning);
            }
            _connStr = "Provider=Microsoft.ACE.OLEDB.12.0;Data Source=" + dbPath + ";";
        }

        ~NewsDatabase() {}

        List<News^>^ LoadAll() {
            List<News^>^ list = gcnew List<News^>();
            OleDbConnection^ conn = GetConn();
            try {
                conn->Open();
                OleDbCommand^ cmd = gcnew OleDbCommand(
                    "SELECT * FROM [Новини] ORDER BY [Дата] DESC", conn);
                OleDbDataReader^ r = cmd->ExecuteReader();

                int idIdx = r->GetOrdinal("ID");
                int dateIdx = r->GetOrdinal("Дата");
                int catIdx = r->GetOrdinal("Категорія");
                int contIdx = r->GetOrdinal("Зміст");
                int surIdx = r->GetOrdinal("Прізвище");
                int nmIdx = r->GetOrdinal("Ім'я");
                int patIdx = r->GetOrdinal("ПоБатькові");

                while (r->Read()) {
                    int id = r->IsDBNull(idIdx) ? 0 : r->GetInt32(idIdx);
                    DateTime dt = r->IsDBNull(dateIdx) ? DateTime::MinValue : r->GetDateTime(dateIdx);
                    String^ cat = r->IsDBNull(catIdx) ? "" : r->GetString(catIdx);
                    String^ cont = r->IsDBNull(contIdx) ? "" : r->GetString(contIdx);
                    String^ sur = r->IsDBNull(surIdx) ? "" : r->GetString(surIdx);
                    String^ nm = r->IsDBNull(nmIdx) ? "" : r->GetString(nmIdx);
                    String^ pat = r->IsDBNull(patIdx) ? "" : r->GetString(patIdx);

                    list->Add(gcnew News(id, dt, cat, cont, sur, nm, pat));
                }
                r->Close();
            }
            catch (Exception^ ex) {
                MessageBox::Show("Помилка завантаження:\n" + ex->Message,
                    "Помилка", MessageBoxButtons::OK, MessageBoxIcon::Error);
            }
            finally { conn->Close(); }
            return list;
        }

        void Add(News^ n) {
            OleDbConnection^ conn = GetConn();
            try {
                conn->Open();
                OleDbCommand^ cmd = gcnew OleDbCommand(
                    "INSERT INTO [Новини] "
                    "([Дата],[Категорія],[Зміст],[Прізвище],[Ім'я],[ПоБатькові]) "
                    "VALUES (?,?,?,?,?,?)",
                    conn);

                OleDbParameter^ p1 = gcnew OleDbParameter();
                p1->OleDbType = OleDbType::Date;
                p1->Value = n->Date;
                cmd->Parameters->Add(p1);

                OleDbParameter^ p2 = gcnew OleDbParameter();
                p2->OleDbType = OleDbType::VarWChar;
                p2->Value = n->Category;
                cmd->Parameters->Add(p2);

                OleDbParameter^ p3 = gcnew OleDbParameter();
                p3->OleDbType = OleDbType::LongVarWChar;
                p3->Value = n->Content;
                cmd->Parameters->Add(p3);

                OleDbParameter^ p4 = gcnew OleDbParameter();
                p4->OleDbType = OleDbType::VarWChar;
                p4->Value = n->Surname;
                cmd->Parameters->Add(p4);

                OleDbParameter^ p5 = gcnew OleDbParameter();
                p5->OleDbType = OleDbType::VarWChar;
                p5->Value = n->Name;
                cmd->Parameters->Add(p5);

                OleDbParameter^ p6 = gcnew OleDbParameter();
                p6->OleDbType = OleDbType::VarWChar;
                p6->Value = String::IsNullOrEmpty(n->Patronymic)
                    ? (Object^)DBNull::Value
                    : (Object^)n->Patronymic;
                cmd->Parameters->Add(p6);

                cmd->ExecuteNonQuery();
            }
            catch (Exception^ ex) {
                MessageBox::Show("Помилка додавання:\n" + ex->Message,
                    "Помилка", MessageBoxButtons::OK, MessageBoxIcon::Error);
            }
            finally { conn->Close(); }
        }

        void Delete(int id) {
            OleDbConnection^ conn = GetConn();
            try {
                conn->Open();
                OleDbCommand^ cmd = gcnew OleDbCommand(
                    "DELETE FROM [Новини] WHERE [ID]=?", conn);
                OleDbParameter^ p = gcnew OleDbParameter();
                p->OleDbType = OleDbType::Integer;
                p->Value = id;
                cmd->Parameters->Add(p);
                cmd->ExecuteNonQuery();
            }
            catch (Exception^ ex) {
                MessageBox::Show("Помилка видалення:\n" + ex->Message,
                    "Помилка", MessageBoxButtons::OK, MessageBoxIcon::Error);
            }
            finally { conn->Close(); }
        }

        void EditContent(int id, DateTime date, String^ cat, String^ content) {
            OleDbConnection^ conn = GetConn();
            try {
                conn->Open();
                OleDbCommand^ cmd = gcnew OleDbCommand(
                    "UPDATE [Новини] "
                    "SET [Дата]=?,[Категорія]=?,[Зміст]=? "
                    "WHERE [ID]=?",
                    conn);

                OleDbParameter^ p1 = gcnew OleDbParameter();
                p1->OleDbType = OleDbType::Date;
                p1->Value = date;
                cmd->Parameters->Add(p1);

                OleDbParameter^ p2 = gcnew OleDbParameter();
                p2->OleDbType = OleDbType::VarWChar;
                p2->Value = cat;
                cmd->Parameters->Add(p2);

                OleDbParameter^ p3 = gcnew OleDbParameter();
                p3->OleDbType = OleDbType::LongVarWChar;
                p3->Value = content;
                cmd->Parameters->Add(p3);

                OleDbParameter^ p4 = gcnew OleDbParameter();
                p4->OleDbType = OleDbType::Integer;
                p4->Value = id;
                cmd->Parameters->Add(p4);

                cmd->ExecuteNonQuery();
            }
            catch (Exception^ ex) {
                MessageBox::Show("Помилка редагування:\n" + ex->Message,
                    "Помилка", MessageBoxButtons::OK, MessageBoxIcon::Error);
            }
            finally { conn->Close(); }
        }

        void EditJournalist(int id, String^ surname, String^ name, String^ patronymic) {
            OleDbConnection^ conn = GetConn();
            try {
                conn->Open();
                OleDbCommand^ cmd = gcnew OleDbCommand(
                    "UPDATE [Новини] "
                    "SET [Прізвище]=?,[Ім'я]=?,[ПоБатькові]=? "
                    "WHERE [ID]=?",
                    conn);

                OleDbParameter^ p1 = gcnew OleDbParameter();
                p1->OleDbType = OleDbType::VarWChar;
                p1->Value = surname;
                cmd->Parameters->Add(p1);

                OleDbParameter^ p2 = gcnew OleDbParameter();
                p2->OleDbType = OleDbType::VarWChar;
                p2->Value = name;
                cmd->Parameters->Add(p2);

                OleDbParameter^ p3 = gcnew OleDbParameter();
                p3->OleDbType = OleDbType::VarWChar;
                p3->Value = String::IsNullOrEmpty(patronymic)
                    ? (Object^)DBNull::Value
                    : (Object^)patronymic;
                cmd->Parameters->Add(p3);

                OleDbParameter^ p4 = gcnew OleDbParameter();
                p4->OleDbType = OleDbType::Integer;
                p4->Value = id;
                cmd->Parameters->Add(p4);

                cmd->ExecuteNonQuery();
            }
            catch (Exception^ ex) {
                MessageBox::Show("Помилка редагування журналіста:\n" + ex->Message,
                    "Помилка", MessageBoxButtons::OK, MessageBoxIcon::Error);
            }
            finally { conn->Close(); }
        }

        List<News^>^ GetByPeriod(DateTime from, DateTime to) {
            List<News^>^ list = gcnew List<News^>();
            OleDbConnection^ conn = GetConn();
            try {
                conn->Open();

                OleDbCommand^ cmd = gcnew OleDbCommand(
                    "SELECT * FROM [Новини] "
                    "WHERE [Дата] >= ? AND [Дата] <= ? "
                    "ORDER BY [Дата] DESC",
                    conn);

                OleDbParameter^ pFrom = gcnew OleDbParameter("?", OleDbType::Date);
                pFrom->Value = from.Date;
                cmd->Parameters->Add(pFrom);

                OleDbParameter^ pTo = gcnew OleDbParameter("?", OleDbType::Date);
                pTo->Value = to.Date.AddDays(1).AddSeconds(-1);
                cmd->Parameters->Add(pTo);

                OleDbDataReader^ r = cmd->ExecuteReader();

                int idIdx = r->GetOrdinal("ID");
                int dateIdx = r->GetOrdinal("Дата");
                int catIdx = r->GetOrdinal("Категорія");
                int contIdx = r->GetOrdinal("Зміст");
                int surIdx = r->GetOrdinal("Прізвище");
                int nmIdx = r->GetOrdinal("Ім'я");
                int patIdx = r->GetOrdinal("ПоБатькові");

                while (r->Read()) {
                    int id = r->IsDBNull(idIdx) ? 0 : r->GetInt32(idIdx);
                    DateTime dt = r->IsDBNull(dateIdx) ? DateTime::MinValue : r->GetDateTime(dateIdx);
                    String^ cat = r->IsDBNull(catIdx) ? "" : r->GetString(catIdx);
                    String^ cont = r->IsDBNull(contIdx) ? "" : r->GetString(contIdx);
                    String^ sur = r->IsDBNull(surIdx) ? "" : r->GetString(surIdx);
                    String^ nm = r->IsDBNull(nmIdx) ? "" : r->GetString(nmIdx);
                    String^ pat = r->IsDBNull(patIdx) ? "" : r->GetString(patIdx);

                    list->Add(gcnew News(id, dt, cat, cont, sur, nm, pat));
                }
                r->Close();
            }
            catch (Exception^ ex) {
                MessageBox::Show("Помилка фільтрації:\n" + ex->Message,
                    "Помилка", MessageBoxButtons::OK, MessageBoxIcon::Error);
            }
            finally { conn->Close(); }
            return list;
        }

        Dictionary<String^, int>^ GetStatsByCategory(DateTime from, DateTime to) {
            Dictionary<String^, int>^ result = gcnew Dictionary<String^, int>();
            for each(News ^ n in GetByPeriod(from, to)) {
                if (!result->ContainsKey(n->Category))
                    result[n->Category] = 0;
                result[n->Category]++;
            }
            return result;
        }

        Dictionary<String^, int>^ GetStatsByJournalist(DateTime from, DateTime to) {
            Dictionary<String^, int>^ result = gcnew Dictionary<String^, int>();
            for each(News ^ n in GetByPeriod(from, to)) {
                String^ fio = n->GetFullName();
                if (!result->ContainsKey(fio))
                    result[fio] = 0;
                result[fio]++;
            }
            return result;
        }
    };
}