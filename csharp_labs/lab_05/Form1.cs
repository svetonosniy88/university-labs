using System.Text;

namespace lab_05
{
    public partial class Form1 : Form
    {
        private string currentPath = "";
        private bool changed;

        public Form1()
        {
            InitializeComponent();
        }

        private bool save_text(string path, string text)
        {
            try
            {
                using StreamWriter writer = new StreamWriter(path, false, new UTF8Encoding(false));
                writer.Write(text);
                return true;
            }
            catch (Exception ex) when (ex is IOException or UnauthorizedAccessException)
            {
                MessageBox.Show(this, ex.Message, "Не удалось записать файл");
                return false;
            }
        }

        private bool save_document(bool choosePath)
        {
            string path = currentPath;
            if (choosePath || path == "")
            {
                saveFileDialog.FileName = Path.GetFileName(currentPath);
                if (saveFileDialog.ShowDialog(this) != DialogResult.OK)
                    return false;
                path = saveFileDialog.FileName;
            }

            if (!save_text(path, inputBox.Text))
                return false;
            currentPath = path;
            changed = false;
            return true;
        }

        private bool confirm_changes()
        {
            if (!changed)
                return true;
            DialogResult answer = MessageBox.Show(this, "Сохранить изменения исходного текста?",
                "Изменения в документе", MessageBoxButtons.YesNoCancel, MessageBoxIcon.Question);
            if (answer == DialogResult.Yes)
                return save_document(false);
            return answer == DialogResult.No;
        }

        private void new_file_Click(object? sender, EventArgs e)
        {
            if (confirm_changes())
            {
                inputBox.Clear();
                resultBox.Clear();
                currentPath = "";
                changed = false;
            }
        }

        private void open_file_Click(object? sender, EventArgs e)
        {
            if (openFileDialog.ShowDialog(this) != DialogResult.OK || !confirm_changes())
                return;
            try
            {
                using StreamReader reader = new StreamReader(openFileDialog.FileName, Encoding.UTF8);
                string text = reader.ReadToEnd();
                inputBox.Text = text.ReplaceLineEndings(Environment.NewLine);
                resultBox.Clear();
                currentPath = openFileDialog.FileName;
                changed = false;
            }
            catch (Exception ex) when (ex is IOException or UnauthorizedAccessException)
            {
                MessageBox.Show(this, ex.Message, "Не удалось открыть файл");
            }
        }

        private void save_file_Click(object? sender, EventArgs e)
        {
            save_document(false);
        }

        private void save_as_Click(object? sender, EventArgs e)
        {
            save_document(true);
        }

        private void save_result_Click(object? sender, EventArgs e)
        {
            saveFileDialog.FileName = "Результат.txt";
            if (saveFileDialog.ShowDialog(this) != DialogResult.OK)
                return;

            string path = saveFileDialog.FileName;
            if (currentPath != "" && string.Equals(Path.GetFullPath(path), Path.GetFullPath(currentPath),
                StringComparison.OrdinalIgnoreCase))
            {
                MessageBox.Show(this, "Выберите для результата другой файл.", "Сохранение результата");
                return;
            }
            save_text(path, resultBox.Text);
        }

        private void process_string_Click(object? sender, EventArgs e)
        {
            resultBox.Text = TextProcessor.process_string(inputBox.Text);
        }

        private void process_chars_Click(object? sender, EventArgs e)
        {
            resultBox.Text = TextProcessor.process_chars(inputBox.Text);
        }

        private void process_stream_Click(object? sender, EventArgs e)
        {
            resultBox.Text = TextProcessor.process_stream(inputBox.Text);
        }

        private void clear_result_Click(object? sender, EventArgs e)
        {
            resultBox.Clear();
        }

        private void about_Click(object? sender, EventArgs e)
        {
            MessageBox.Show(this, "Создать файл целых чисел: для каждой строки записать количество слов. "
                + "Слова разделены пробелами. Пустая строка и строка из одних пробелов дают 0.", "Вариант 4");
        }

        private void inputBox_TextChanged(object? sender, EventArgs e)
        {
            changed = true;
            resultBox.Clear();
        }

        private void exit_Click(object? sender, EventArgs e)
        {
            Close();
        }

        private void Form1_FormClosing(object? sender, FormClosingEventArgs e)
        {
            if (!confirm_changes())
                e.Cancel = true;
        }
    }
}
