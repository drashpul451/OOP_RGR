#pragma once
#include "Student.h"
#include "StudentGroup.h"
#include "HistoryManager.h"

namespace Project16 {

    using namespace System;
    using namespace System::ComponentModel;
    using namespace System::Collections;
    using namespace System::Windows::Forms;
    using namespace System::Data;
    using namespace System::Drawing;

    // Global student group
    static StudentGroup* g_studentGroup = nullptr;
    static const std::string AUTO_SAVE_FILE = "auto_backup.bin";

    // Helper to convert System::String to std::string
    static std::string ToStdString(System::String^ str)
    {
        std::string result = "";
        if (str != nullptr)
        {
            for (int i = 0; i < str->Length; i++)
            {
                result += (char)str[i];
            }
        }
        return result;
    }

    // Helper to convert std::string to System::String
    static System::String^ ToSystemString(const std::string& str)
    {
        return gcnew System::String(str.c_str());
    }

    /// <summary>
    /// Main application form for Student Group Management System
    /// </summary>
    public ref class MyForm : public System::Windows::Forms::Form
    {
    public:
        MyForm(void)
        {
            m_historyManager = new HistoryManager();
            InitializeComponent();
            LoadStudentData();
            UpdateUndoRedoButtons();
        }

    protected:
        /// <summary>
        /// Clean up any resources being used.
        /// </summary>
        ~MyForm()
        {
            if (m_historyManager)
            {
                delete m_historyManager;
            }
            if (components)
            {
                delete components;
            }
        }

    private:
        // UI Controls
        MenuStrip^ menuStrip;
        ToolStripMenuItem^ fileMenu;
        ToolStripMenuItem^ studentMenu;
        ToolStripMenuItem^ viewMenu;
        ToolStripMenuItem^ helpMenu;

        TabControl^ tabControl;
        TabPage^ studentListTab;
        TabPage^ statisticsTab;

        DataGridView^ studentListGrid;
        DataGridView^ statisticsGrid;

        Button^ addStudentBtn;
        Button^ editStudentBtn;
        Button^ deleteStudentBtn;
        Button^ undoBtn;
        Button^ redoBtn;
        Button^ restoreBtn;

        StatusStrip^ statusStrip;
        ToolStripStatusLabel^ statusBarLabel;

        System::ComponentModel::Container ^components;
        HistoryManager* m_historyManager;

#pragma region Windows Form Designer generated code
        /// <summary>
        /// Required method for Designer support - do not modify
        /// the contents of this method with the code editor.
        /// </summary>
        void InitializeComponent(void)
        {
            this->components = gcnew System::ComponentModel::Container();
            this->Size = System::Drawing::Size(1000, 700);
            this->Text = L"Student Group Management System";
            this->StartPosition = FormStartPosition::CenterScreen;
            this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;

            // Create Menu Strip
            menuStrip = gcnew MenuStrip();

            // File Menu
            fileMenu = gcnew ToolStripMenuItem(L"&File");
            fileMenu->DropDownItems->Add(L"&New Group", nullptr, gcnew EventHandler(this, &MyForm::OnFileNew));
            fileMenu->DropDownItems->Add(L"&Open", nullptr, gcnew EventHandler(this, &MyForm::OnFileOpen));
            fileMenu->DropDownItems->Add(L"&Save", nullptr, gcnew EventHandler(this, &MyForm::OnFileSave));
            fileMenu->DropDownItems->Add(gcnew ToolStripSeparator());
            fileMenu->DropDownItems->Add(L"E&xit", nullptr, gcnew EventHandler(this, &MyForm::OnFileExit));

            // Student Menu
            studentMenu = gcnew ToolStripMenuItem(L"&Student");
            studentMenu->DropDownItems->Add(L"&Add Student", nullptr, gcnew EventHandler(this, &MyForm::OnAddStudent));
            studentMenu->DropDownItems->Add(L"&Edit Student", nullptr, gcnew EventHandler(this, &MyForm::OnEditStudent));
            studentMenu->DropDownItems->Add(L"&Delete Student", nullptr, gcnew EventHandler(this, &MyForm::OnDeleteStudent));

            // View Menu
            viewMenu = gcnew ToolStripMenuItem(L"&View");
            viewMenu->DropDownItems->Add(L"&Restore", nullptr, gcnew EventHandler(this, &MyForm::OnRestore));

            // Help Menu
            helpMenu = gcnew ToolStripMenuItem(L"&Help");
            helpMenu->DropDownItems->Add(L"&About", nullptr, gcnew EventHandler(this, &MyForm::OnAbout));

            menuStrip->Items->Add(fileMenu);
            menuStrip->Items->Add(studentMenu);
            menuStrip->Items->Add(viewMenu);
            menuStrip->Items->Add(helpMenu);

            this->MainMenuStrip = menuStrip;
            this->Controls->Add(menuStrip);

            // Create Tab Control
            tabControl = gcnew TabControl();
            tabControl->Dock = DockStyle::Fill;
            tabControl->Top = menuStrip->Height;
            tabControl->Height = this->Height - menuStrip->Height - 50;

            // Student List Tab
            studentListTab = gcnew TabPage(L"Student List");
            studentListGrid = gcnew DataGridView();
            studentListGrid->Dock = DockStyle::Fill;
            studentListGrid->AllowUserToAddRows = false;
            studentListGrid->ReadOnly = true;
            studentListGrid->AutoSizeColumnsMode = DataGridViewAutoSizeColumnsMode::AllCells;
            studentListGrid->SelectionMode = DataGridViewSelectionMode::FullRowSelect;

            studentListTab->Controls->Add(studentListGrid);

            // Statistics Tab
            statisticsTab = gcnew TabPage(L"Statistics");
            statisticsGrid = gcnew DataGridView();
            statisticsGrid->Dock = DockStyle::Fill;
            statisticsGrid->AllowUserToAddRows = false;
            statisticsGrid->ReadOnly = true;
            statisticsGrid->AutoSizeColumnsMode = DataGridViewAutoSizeColumnsMode::AllCells;
            statisticsTab->Controls->Add(statisticsGrid);

            tabControl->TabPages->Add(studentListTab);
            tabControl->TabPages->Add(statisticsTab);

            this->Controls->Add(tabControl);
            tabControl->BringToFront();
            // Create Buttons Panel
            Panel^ buttonPanel = gcnew Panel();
            buttonPanel->Dock = DockStyle::Bottom;
            buttonPanel->Height = 40;
            buttonPanel->BackColor = System::Drawing::Color::LightGray;

            addStudentBtn = gcnew Button();
            addStudentBtn->Text = L"Add Student";
            addStudentBtn->Location = System::Drawing::Point(10, 8);
            addStudentBtn->Size = System::Drawing::Size(90, 25);
            addStudentBtn->Click += gcnew EventHandler(this, &MyForm::OnAddStudent);

            editStudentBtn = gcnew Button();
            editStudentBtn->Text = L"Edit Student";
            editStudentBtn->Location = System::Drawing::Point(110, 8);
            editStudentBtn->Size = System::Drawing::Size(90, 25);
            editStudentBtn->Click += gcnew EventHandler(this, &MyForm::OnEditStudent);

            deleteStudentBtn = gcnew Button();
            deleteStudentBtn->Text = L"Delete";
            deleteStudentBtn->Location = System::Drawing::Point(210, 8);
            deleteStudentBtn->Size = System::Drawing::Size(90, 25);
            deleteStudentBtn->Click += gcnew EventHandler(this, &MyForm::OnDeleteStudent);

            restoreBtn = gcnew Button();
            restoreBtn->Text = L"Restore";
            restoreBtn->Location = System::Drawing::Point(310, 8);
            restoreBtn->Size = System::Drawing::Size(90, 25);
            restoreBtn->Click += gcnew EventHandler(this, &MyForm::OnRestore);

            undoBtn = gcnew Button();
            undoBtn->Text = L"Undo";
            undoBtn->Location = System::Drawing::Point(410, 8);
            undoBtn->Size = System::Drawing::Size(90, 25);
            undoBtn->Click += gcnew EventHandler(this, &MyForm::OnUndo);
            undoBtn->Enabled = false;

            redoBtn = gcnew Button();
            redoBtn->Text = L"Redo";
            redoBtn->Location = System::Drawing::Point(510, 8);
            redoBtn->Size = System::Drawing::Size(90, 25);
            redoBtn->Click += gcnew EventHandler(this, &MyForm::OnRedo);
            redoBtn->Enabled = false;

            buttonPanel->Controls->Add(addStudentBtn);
            buttonPanel->Controls->Add(editStudentBtn);
            buttonPanel->Controls->Add(deleteStudentBtn);
            buttonPanel->Controls->Add(restoreBtn);
            buttonPanel->Controls->Add(undoBtn);
            buttonPanel->Controls->Add(redoBtn);

            this->Controls->Add(buttonPanel);

            // Status Bar
            statusStrip = gcnew StatusStrip();
            statusBarLabel = gcnew ToolStripStatusLabel(L"Ready");
            statusStrip->Items->Add(statusBarLabel);
            this->Controls->Add(statusStrip);
        }
#pragma endregion

    private:
        // File menu handlers
        void OnFileNew(System::Object^ sender, System::EventArgs^ e)
        {
            if (g_studentGroup != nullptr)
            {
                delete g_studentGroup;
            }

            g_studentGroup = new StudentGroup("New Group");
            m_historyManager->Clear();
            this->Text = "Student Group Management System - [New Group]";
            RefreshStudentList();
            RefreshStatistics();
            UpdateStatusBar("New group created");
            UpdateUndoRedoButtons();
        }

        void OnFileOpen(System::Object^ sender, System::EventArgs^ e)
        {
            OpenFileDialog^ openFileDialog = gcnew OpenFileDialog();
            openFileDialog->Filter = "Text files (*.txt)|*.txt|All files (*.*)|*.*";
            openFileDialog->InitialDirectory = System::Environment::GetFolderPath(System::Environment::SpecialFolder::MyDocuments);

            if (openFileDialog->ShowDialog() == System::Windows::Forms::DialogResult::OK)
            {
                System::String^ filePath = openFileDialog->FileName;
                std::string cppFilePath = ToStdString(filePath);

                if (g_studentGroup != nullptr)
                {
                    delete g_studentGroup;
                }

                g_studentGroup = new StudentGroup();
                m_historyManager->Clear();

                if (g_studentGroup->loadFromFile(cppFilePath))
                {
                    this->Text = "Student Group Management System - " + System::IO::Path::GetFileName(filePath);
                    RefreshStudentList();
                    RefreshStatistics();
                    UpdateStatusBar("File loaded: " + System::IO::Path::GetFileName(filePath));
                    UpdateUndoRedoButtons();
                    AutoSave();
                }
                else
                {
                    MessageBox::Show("Failed to load file!", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
                    UpdateStatusBar("Failed to load file");
                }
            }
        }

        void OnFileSave(System::Object^ sender, System::EventArgs^ e)
        {
            if (g_studentGroup == nullptr)
            {
                MessageBox::Show("No group loaded. Please create or open a group first.", "Info");
                return;
            }

            SaveFileDialog^ saveFileDialog = gcnew SaveFileDialog();
            saveFileDialog->Filter = "Text files (*.txt)|*.txt|All files (*.*)|*.*";
            saveFileDialog->InitialDirectory = System::Environment::GetFolderPath(System::Environment::SpecialFolder::MyDocuments);

            if (saveFileDialog->ShowDialog() == System::Windows::Forms::DialogResult::OK)
            {
                System::String^ filePath = saveFileDialog->FileName;
                std::string cppFilePath = ToStdString(filePath);

                if (g_studentGroup->saveToFile(cppFilePath))
                {
                    UpdateStatusBar("File saved successfully");
                    MessageBox::Show("File saved successfully!", "Success");
                }
                else
                {
                    MessageBox::Show("Failed to save file!", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
                }
            }
        }

        void OnFileExit(System::Object^ sender, System::EventArgs^ e)
        {
            if (g_studentGroup != nullptr)
            {
                delete g_studentGroup;
                g_studentGroup = nullptr;
            }
            Application::Exit();
        }

        // Student menu handlers
        void OnAddStudent(System::Object^ sender, System::EventArgs^ e)
        {
            if (g_studentGroup == nullptr)
            {
                MessageBox::Show("Please create or open a group first.", "Info");
                OnFileNew(sender, e);
                return;
            }

            Form^ addForm = gcnew Form();
            addForm->Text = L"Add New Student";
            addForm->Size = System::Drawing::Size(420, 380);
            addForm->StartPosition = FormStartPosition::CenterParent;

            Label^ nameLabel = gcnew Label();
            nameLabel->Text = L"Full Name:";
            nameLabel->Location = System::Drawing::Point(10, 10);
            nameLabel->Size = System::Drawing::Size(80, 20);

            TextBox^ nameBox = gcnew TextBox();
            nameBox->Location = System::Drawing::Point(100, 10);
            nameBox->Size = System::Drawing::Size(280, 20);

            Label^ idLabel = gcnew Label();
            idLabel->Text = L"Student ID:";
            idLabel->Location = System::Drawing::Point(10, 40);
            idLabel->Size = System::Drawing::Size(80, 20);

            TextBox^ idBox = gcnew TextBox();
            idBox->Location = System::Drawing::Point(100, 40);
            idBox->Size = System::Drawing::Size(280, 20);

            Label^ groupLabel = gcnew Label();
            groupLabel->Text = L"Group:";
            groupLabel->Location = System::Drawing::Point(10, 70);
            groupLabel->Size = System::Drawing::Size(80, 20);

            TextBox^ groupBox = gcnew TextBox();
            groupBox->Location = System::Drawing::Point(100, 70);
            groupBox->Size = System::Drawing::Size(280, 20);

            Label^ gradesLabel = gcnew Label();
            gradesLabel->Text = L"Grades (space-separated):";
            gradesLabel->Location = System::Drawing::Point(10, 100);
            gradesLabel->Size = System::Drawing::Size(150, 20);

            TextBox^ gradesBox = gcnew TextBox();
            gradesBox->Location = System::Drawing::Point(100, 130);
            gradesBox->Size = System::Drawing::Size(280, 150);
            gradesBox->Multiline = true;
            gradesBox->ScrollBars = ScrollBars::Vertical;

            Button^ okBtn = gcnew Button();
            okBtn->Text = L"OK";
            okBtn->Location = System::Drawing::Point(220, 300);
            okBtn->Size = System::Drawing::Size(80, 25);
            okBtn->DialogResult = System::Windows::Forms::DialogResult::OK;

            Button^ cancelBtn = gcnew Button();
            cancelBtn->Text = L"Cancel";
            cancelBtn->Location = System::Drawing::Point(310, 300);
            cancelBtn->Size = System::Drawing::Size(80, 25);
            cancelBtn->DialogResult = System::Windows::Forms::DialogResult::Cancel;

            addForm->Controls->Add(nameLabel);
            addForm->Controls->Add(nameBox);
            addForm->Controls->Add(idLabel);
            addForm->Controls->Add(idBox);
            addForm->Controls->Add(groupLabel);
            addForm->Controls->Add(groupBox);
            addForm->Controls->Add(gradesLabel);
            addForm->Controls->Add(gradesBox);
            addForm->Controls->Add(okBtn);
            addForm->Controls->Add(cancelBtn);

            if (addForm->ShowDialog() == System::Windows::Forms::DialogResult::OK)
            {
                if (nameBox->Text->Length > 0 && idBox->Text->Length > 0)
                {
                    SaveToHistory();

                    std::string name = ToStdString(nameBox->Text);
                    std::string id = ToStdString(idBox->Text);
                    std::string group = ToStdString(groupBox->Text);

                    Student student(name, id, group);

                    System::String^ gradesText = gradesBox->Text;
                    array<System::String^>^ gradeArray = gradesText->Split(L' ', L'\n', L'\t', L'\r');

                    for each (System::String^ gradeStr in gradeArray)
                    {
                        System::String^ trimmed = gradeStr->Trim();
                        if (trimmed->Length > 0)
                        {
                            try
                            {
                                double grade = System::Double::Parse(trimmed);
                                student.addGrade(grade);
                            }
                            catch (System::FormatException^)
                            {
                            }
                        }
                    }

                    g_studentGroup->addStudent(student);
                    RefreshStudentList();
                    RefreshStatistics();
                    UpdateStatusBar("Student added: " + nameBox->Text);
                    AutoSave();
                }
                else
                {
                    MessageBox::Show("Please fill in all required fields.", "Warning");
                }
            }

            delete addForm;
        }

        void OnEditStudent(System::Object^ sender, System::EventArgs^ e)
        {
            if (studentListGrid->SelectedRows->Count == 0)
            {
                MessageBox::Show("Please select a student to edit.", "Info");
                return;
            }

            int selectedIndex = studentListGrid->SelectedRows[0]->Index;

            if (selectedIndex >= 0 && selectedIndex < g_studentGroup->getStudentCount())
            {
                Student& student = g_studentGroup->getStudents()[selectedIndex];

                Form^ editForm = gcnew Form();
                editForm->Text = L"Edit Student";
                editForm->Size = System::Drawing::Size(420, 380);
                editForm->StartPosition = FormStartPosition::CenterParent;

                Label^ nameLabel = gcnew Label();
                nameLabel->Text = L"Full Name:";
                nameLabel->Location = System::Drawing::Point(10, 10);
                nameLabel->Size = System::Drawing::Size(80, 20);

                TextBox^ nameBox = gcnew TextBox();
                nameBox->Text = ToSystemString(student.getFullName());
                nameBox->Location = System::Drawing::Point(100, 10);
                nameBox->Size = System::Drawing::Size(280, 20);

                Label^ idLabel = gcnew Label();
                idLabel->Text = L"Student ID:";
                idLabel->Location = System::Drawing::Point(10, 40);
                idLabel->Size = System::Drawing::Size(80, 20);

                TextBox^ idBox = gcnew TextBox();
                idBox->Text = ToSystemString(student.getStudentId());
                idBox->ReadOnly = true;
                idBox->Location = System::Drawing::Point(100, 40);
                idBox->Size = System::Drawing::Size(280, 20);

                Label^ groupLabel = gcnew Label();
                groupLabel->Text = L"Group:";
                groupLabel->Location = System::Drawing::Point(10, 70);
                groupLabel->Size = System::Drawing::Size(80, 20);

                TextBox^ groupBox = gcnew TextBox();
                groupBox->Text = ToSystemString(student.getGroup());
                groupBox->Location = System::Drawing::Point(100, 70);
                groupBox->Size = System::Drawing::Size(280, 20);

                Label^ gradesLabel = gcnew Label();
                gradesLabel->Text = L"Grades (space-separated):";
                gradesLabel->Location = System::Drawing::Point(10, 100);
                gradesLabel->Size = System::Drawing::Size(150, 20);

                TextBox^ gradesBox = gcnew TextBox();
                const auto& grades = student.getGrades();
                System::String^ gradesStr = "";
                for (size_t i = 0; i < grades.size(); ++i)
                {
                    gradesStr += System::Convert::ToString(grades[i]);
                    if (i < grades.size() - 1) gradesStr += " ";
                }
                gradesBox->Text = gradesStr;
                gradesBox->Location = System::Drawing::Point(100, 130);
                gradesBox->Size = System::Drawing::Size(280, 150);
                gradesBox->Multiline = true;
                gradesBox->ScrollBars = ScrollBars::Vertical;

                Button^ okBtn = gcnew Button();
                okBtn->Text = L"OK";
                okBtn->Location = System::Drawing::Point(220, 300);
                okBtn->Size = System::Drawing::Size(80, 25);
                okBtn->DialogResult = System::Windows::Forms::DialogResult::OK;

                Button^ cancelBtn = gcnew Button();
                cancelBtn->Text = L"Cancel";
                cancelBtn->Location = System::Drawing::Point(310, 300);
                cancelBtn->Size = System::Drawing::Size(80, 25);
                cancelBtn->DialogResult = System::Windows::Forms::DialogResult::Cancel;

                editForm->Controls->Add(nameLabel);
                editForm->Controls->Add(nameBox);
                editForm->Controls->Add(idLabel);
                editForm->Controls->Add(idBox);
                editForm->Controls->Add(groupLabel);
                editForm->Controls->Add(groupBox);
                editForm->Controls->Add(gradesLabel);
                editForm->Controls->Add(gradesBox);
                editForm->Controls->Add(okBtn);
                editForm->Controls->Add(cancelBtn);

                if (editForm->ShowDialog() == System::Windows::Forms::DialogResult::OK)
                {
                    if (nameBox->Text->Length > 0)
                    {
                        SaveToHistory();

                        std::string name = ToStdString(nameBox->Text);
                        student.setFullName(name);
                        student.setGroup(ToStdString(groupBox->Text));

                        student.clearGrades();
                        System::String^ gradesText = gradesBox->Text;
                        array<System::String^>^ gradeArray = gradesText->Split(L' ', L'\n', L'\t', L'\r');

                        for each (System::String^ gradeStr in gradeArray)
                        {
                            System::String^ trimmed = gradeStr->Trim();
                            if (trimmed->Length > 0)
                            {
                                try
                                {
                                    double grade = System::Double::Parse(trimmed);
                                    student.addGrade(grade);
                                }
                                catch (System::FormatException^)
                                {
                                }
                            }
                        }

                        RefreshStudentList();
                        RefreshStatistics();
                        UpdateStatusBar("Student updated: " + nameBox->Text);
                        AutoSave();
                    }
                }

                delete editForm;
            }
        }

        void OnDeleteStudent(System::Object^ sender, System::EventArgs^ e)
        {
            if (studentListGrid->SelectedRows->Count == 0)
            {
                MessageBox::Show("Please select a student to delete.", "Info");
                return;
            }

            int selectedIndex = studentListGrid->SelectedRows[0]->Index;

            if (selectedIndex >= 0 && selectedIndex < g_studentGroup->getStudentCount())
            {
                const Student& student = g_studentGroup->getStudents()[selectedIndex];
                System::String^ fullName = ToSystemString(student.getFullName());

                System::Windows::Forms::DialogResult result = MessageBox::Show(
                    "Are you sure you want to delete " + fullName + "?",
                    "Confirm Delete",
                    MessageBoxButtons::YesNo,
                    MessageBoxIcon::Question
                );

                if (result == System::Windows::Forms::DialogResult::Yes)
                {
                    SaveToHistory();
                    g_studentGroup->removeStudentByIndex(selectedIndex);
                    RefreshStudentList();
                    RefreshStatistics();
                    UpdateStatusBar("Student deleted: " + fullName);
                    AutoSave();
                }
            }
        }

        void OnRestore(System::Object^ sender, System::EventArgs^ e)
        {
            if (g_studentGroup == nullptr)
            {
                g_studentGroup = new StudentGroup("Default Group");
            }

            if (g_studentGroup->loadFromBinaryFile(AUTO_SAVE_FILE))
            {
                RefreshStudentList();
                RefreshStatistics();
                UpdateStatusBar("Data restored from last backup");
                MessageBox::Show("Data successfully restored from backup!", "Success");
            }
            else
            {
                UpdateStatusBar("Failed to restore backup");
                MessageBox::Show("No backup file found or failed to restore.", "Info");
            }
        }

        void OnUndo(System::Object^ sender, System::EventArgs^ e)
        {
            if (m_historyManager == nullptr)
            {
                MessageBox::Show("History manager not initialized!", "Error");
                return;
            }

            if (!m_historyManager->CanUndo())
            {
                MessageBox::Show("Nothing to undo.", "Info");
                return;
            }

            if (g_studentGroup == nullptr)
            {
                return;
            }

            StudentGroup* undoState = m_historyManager->Undo(g_studentGroup);
            if (undoState != nullptr)
            {
                delete g_studentGroup;
                g_studentGroup = undoState;
                RefreshStudentList();
                RefreshStatistics();
                UpdateStatusBar("Undo applied");
                UpdateUndoRedoButtons();
            }
            else
            {
                MessageBox::Show("Failed to undo.", "Error");
            }
        }

        void OnRedo(System::Object^ sender, System::EventArgs^ e)
        {
            if (m_historyManager == nullptr)
            {
                MessageBox::Show("History manager not initialized!", "Error");
                return;
            }

            if (!m_historyManager->CanRedo())
            {
                MessageBox::Show("Nothing to redo.", "Info");
                return;
            }

            if (g_studentGroup == nullptr)
            {
                return;
            }

            StudentGroup* redoState = m_historyManager->Redo(g_studentGroup);
            if (redoState != nullptr)
            {
                delete g_studentGroup;
                g_studentGroup = redoState;
                RefreshStudentList();
                RefreshStatistics();
                UpdateStatusBar("Redo applied");
                UpdateUndoRedoButtons();
            }
            else
            {
                MessageBox::Show("Failed to redo.", "Error");
            }
        }

        void OnAbout(System::Object^ sender, System::EventArgs^ e)
        {
            MessageBox::Show(
                "Student Group Management System\n\n"
                "Version 1.0\n\n"
                "A comprehensive application for managing student groups,\n"
                "tracking grades, and calculating academic performance statistics.\n\n"
                "© 2024",
                "About"
            );
        }

        // Utility methods
        void LoadStudentData()
        {
            if (g_studentGroup == nullptr)
            {
                g_studentGroup = new StudentGroup("Default Group");
            }
        }

        void RefreshStudentList()
        {
            if (g_studentGroup == nullptr) return;

            studentListGrid->DataSource = nullptr;

            System::Data::DataTable^ dt = gcnew System::Data::DataTable();
            dt->Columns->Add("Name");
            dt->Columns->Add("Student ID");
            dt->Columns->Add("Group");
            dt->Columns->Add("Email");
            dt->Columns->Add("GPA");
            dt->Columns->Add("Performance");
            dt->Columns->Add("Grade Count");

            const auto& students = g_studentGroup->getStudents();
            for (const auto& student : students)
            {
                System::String^ name = ToSystemString(student.getFullName());
                System::String^ id = ToSystemString(student.getStudentId());
                System::String^ group = ToSystemString(student.getGroup());
                System::String^ email = ToSystemString(student.getEmail());
                System::String^ gpa = System::Convert::ToString(System::Math::Round(student.getGPA(), 2));
                System::String^ performance = ToSystemString(student.getPerformanceLevel());
                System::String^ gradeCount = System::Convert::ToString(student.getGradeCount());

                dt->Rows->Add(name, id, group, email, gpa, performance, gradeCount);
            }

            studentListGrid->DataSource = dt;
        }

        void RefreshStatistics()
        {
            if (g_studentGroup == nullptr) return;

            statisticsGrid->DataSource = nullptr;

            System::Data::DataTable^ dt = gcnew System::Data::DataTable();
            dt->Columns->Add("Statistic");
            dt->Columns->Add("Value");

            System::String^ groupName = ToSystemString(g_studentGroup->getGroupName());
            System::String^ studentCount = System::Convert::ToString(g_studentGroup->getStudentCount());
            System::String^ avgGPA = System::Convert::ToString(System::Math::Round(g_studentGroup->getGroupAverageGPA(), 2));
            System::String^ highestGPA = System::Convert::ToString(System::Math::Round(g_studentGroup->getHighestGPA(), 2));
            System::String^ lowestGPA = System::Convert::ToString(System::Math::Round(g_studentGroup->getLowestGPA(), 2));
            System::String^ aboveThreshold = System::Convert::ToString(g_studentGroup->getStudentsAboveThreshold(80));
            System::String^ failing = System::Convert::ToString(g_studentGroup->getFailingStudents());

            dt->Rows->Add("Group Name", groupName);
            dt->Rows->Add("Total Students", studentCount);
            dt->Rows->Add("Average GPA", avgGPA);
            dt->Rows->Add("Highest GPA", highestGPA);
            dt->Rows->Add("Lowest GPA", lowestGPA);
            dt->Rows->Add("Students with GPA >= 80", aboveThreshold);
            dt->Rows->Add("Failing Students (GPA < 60)", failing);

            statisticsGrid->DataSource = dt;
        }

        void UpdateStatusBar(System::String^ message)
        {
            statusBarLabel->Text = message + " - " + System::DateTime::Now.ToString("HH:mm:ss");
        }

        void UpdateUndoRedoButtons()
        {
            if (m_historyManager == nullptr) return;

            if (undoBtn != nullptr)
                undoBtn->Enabled = m_historyManager->CanUndo();
            if (redoBtn != nullptr)
                redoBtn->Enabled = m_historyManager->CanRedo();
        }

        void AutoSave()
        {
            if (g_studentGroup != nullptr)
            {
                g_studentGroup->saveToBinaryFile(AUTO_SAVE_FILE);
            }
        }

        void SaveToHistory()
        {
            if (g_studentGroup != nullptr && m_historyManager != nullptr)
            {
                m_historyManager->SaveState(g_studentGroup);
                UpdateUndoRedoButtons();
                UpdateStatusBar("State saved to history");
            }
        }
    };
}
