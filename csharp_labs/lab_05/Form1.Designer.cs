namespace lab_05
{
    partial class Form1
    {
        private System.ComponentModel.IContainer components;
        private MenuStrip mainMenu;
        private TableLayoutPanel layout;
        private Label inputLabel;
        private Label resultLabel;
        private TextBox inputBox;
        private TextBox resultBox;
        private OpenFileDialog openFileDialog;
        private SaveFileDialog saveFileDialog;
        private ToolStripMenuItem fileMenu;
        private ToolStripMenuItem newMenuItem;
        private ToolStripMenuItem openMenuItem;
        private ToolStripMenuItem saveMenuItem;
        private ToolStripMenuItem saveAsMenuItem;
        private ToolStripMenuItem saveResultMenuItem;
        private ToolStripMenuItem exitMenuItem;
        private ToolStripMenuItem processMenu;
        private ToolStripMenuItem processStringMenuItem;
        private ToolStripMenuItem processCharsMenuItem;
        private ToolStripMenuItem processStreamMenuItem;
        private ToolStripMenuItem clearResultMenuItem;
        private ToolStripMenuItem helpMenu;
        private ToolStripMenuItem aboutMenuItem;

        protected override void Dispose(bool disposing)
        {
            if (disposing && components != null)
                components.Dispose();
            base.Dispose(disposing);
        }

        private void InitializeComponent()
        {
            components = new System.ComponentModel.Container();
            mainMenu = new MenuStrip();
            layout = new TableLayoutPanel();
            inputLabel = new Label();
            resultLabel = new Label();
            inputBox = new TextBox();
            resultBox = new TextBox();
            openFileDialog = new OpenFileDialog();
            saveFileDialog = new SaveFileDialog();
            fileMenu = new ToolStripMenuItem();
            newMenuItem = new ToolStripMenuItem();
            openMenuItem = new ToolStripMenuItem();
            saveMenuItem = new ToolStripMenuItem();
            saveAsMenuItem = new ToolStripMenuItem();
            saveResultMenuItem = new ToolStripMenuItem();
            exitMenuItem = new ToolStripMenuItem();
            processMenu = new ToolStripMenuItem();
            processStringMenuItem = new ToolStripMenuItem();
            processCharsMenuItem = new ToolStripMenuItem();
            processStreamMenuItem = new ToolStripMenuItem();
            clearResultMenuItem = new ToolStripMenuItem();
            helpMenu = new ToolStripMenuItem();
            aboutMenuItem = new ToolStripMenuItem();
            components.Add(openFileDialog);
            components.Add(saveFileDialog);
            mainMenu.SuspendLayout();
            layout.SuspendLayout();
            SuspendLayout();

            mainMenu.Name = "mainMenu";
            mainMenu.Items.AddRange(new ToolStripItem[] { fileMenu, processMenu, helpMenu });
            fileMenu.DropDownItems.AddRange(new ToolStripItem[] { newMenuItem, openMenuItem, saveMenuItem, saveAsMenuItem, saveResultMenuItem, exitMenuItem });
            processMenu.DropDownItems.AddRange(new ToolStripItem[] { processStringMenuItem, processCharsMenuItem, processStreamMenuItem, clearResultMenuItem });
            helpMenu.DropDownItems.Add(aboutMenuItem);
            fileMenu.Name = "fileMenu";
            fileMenu.Text = "Файл";

            newMenuItem.Name = "newMenuItem";
            newMenuItem.Text = "Создать";
            newMenuItem.Click += new_file_Click;

            openMenuItem.Name = "openMenuItem";
            openMenuItem.Text = "Открыть…";
            openMenuItem.Click += open_file_Click;

            saveMenuItem.Name = "saveMenuItem";
            saveMenuItem.Text = "Сохранить";
            saveMenuItem.Click += save_file_Click;

            saveAsMenuItem.Name = "saveAsMenuItem";
            saveAsMenuItem.Text = "Сохранить как…";
            saveAsMenuItem.Click += save_as_Click;

            saveResultMenuItem.Name = "saveResultMenuItem";
            saveResultMenuItem.Text = "Сохранить результат…";
            saveResultMenuItem.Click += save_result_Click;

            exitMenuItem.Name = "exitMenuItem";
            exitMenuItem.Text = "Выход";
            exitMenuItem.Click += exit_Click;

            processMenu.Name = "processMenu";
            processMenu.Text = "Обработка";

            processStringMenuItem.Name = "processStringMenuItem";
            processStringMenuItem.Text = "Метод 1 — String";
            processStringMenuItem.Click += process_string_Click;

            processCharsMenuItem.Name = "processCharsMenuItem";
            processCharsMenuItem.Text = "Метод 2 — Посимвольный перебор";
            processCharsMenuItem.Click += process_chars_Click;

            processStreamMenuItem.Name = "processStreamMenuItem";
            processStreamMenuItem.Text = "Метод 3 — StreamReader";
            processStreamMenuItem.Click += process_stream_Click;

            clearResultMenuItem.Name = "clearResultMenuItem";
            clearResultMenuItem.Text = "Очистить результат";
            clearResultMenuItem.Click += clear_result_Click;

            helpMenu.Name = "helpMenu";
            helpMenu.Text = "Справка";

            aboutMenuItem.Name = "aboutMenuItem";
            aboutMenuItem.Text = "Условие задачи";
            aboutMenuItem.Click += about_Click;

            layout.Name = "layout";
            layout.Dock = DockStyle.Fill;
            layout.Padding = new Padding(8);
            layout.ColumnCount = 2;
            layout.ColumnStyles.Add(new ColumnStyle(SizeType.Percent, 50F));
            layout.ColumnStyles.Add(new ColumnStyle(SizeType.Percent, 50F));
            layout.RowCount = 2;
            layout.RowStyles.Add(new RowStyle(SizeType.AutoSize));
            layout.RowStyles.Add(new RowStyle(SizeType.Percent, 100F));
            layout.Controls.Add(inputLabel, 0, 0);
            layout.Controls.Add(resultLabel, 1, 0);
            layout.Controls.Add(inputBox, 0, 1);
            layout.Controls.Add(resultBox, 1, 1);

            inputLabel.Name = "inputLabel";
            inputLabel.AutoSize = true;
            inputLabel.Text = "Исходный текст";
            resultLabel.Name = "resultLabel";
            resultLabel.AutoSize = true;
            resultLabel.Text = "Результат обработки";

            inputBox.Name = "inputBox";
            inputBox.Multiline = true;
            inputBox.WordWrap = false;
            inputBox.ScrollBars = ScrollBars.Both;
            inputBox.Dock = DockStyle.Fill;
            inputBox.MaxLength = 0;
            inputBox.TabIndex = 0;
            inputBox.TextChanged += inputBox_TextChanged;

            resultBox.Name = "resultBox";
            resultBox.Multiline = true;
            resultBox.WordWrap = false;
            resultBox.ScrollBars = ScrollBars.Both;
            resultBox.Dock = DockStyle.Fill;
            resultBox.MaxLength = 0;
            resultBox.TabIndex = 1;
            resultBox.ReadOnly = true;

            openFileDialog.Filter = "Текстовые файлы (*.txt)|*.txt|Все файлы (*.*)|*.*";
            openFileDialog.RestoreDirectory = true;
            saveFileDialog.Filter = "Текстовые файлы (*.txt)|*.txt|Все файлы (*.*)|*.*";
            saveFileDialog.RestoreDirectory = true;
            saveFileDialog.DefaultExt = "txt";
            AutoScaleDimensions = new SizeF(7F, 15F);
            AutoScaleMode = AutoScaleMode.Font;
            ClientSize = new Size(800, 420);
            MinimumSize = new Size(500, 300);
            Controls.Add(layout);
            Controls.Add(mainMenu);
            MainMenuStrip = mainMenu;
            Name = "Form1";
            Text = "Лабораторная №5 — вариант 4";
            FormClosing += Form1_FormClosing;
            mainMenu.ResumeLayout(false);
            mainMenu.PerformLayout();
            layout.ResumeLayout(false);
            layout.PerformLayout();
            ResumeLayout(false);
            PerformLayout();
        }
    }
}
