using System.Text;

namespace lab_05
{
    internal static class TextProcessor
    {
        private static void append_count(StringBuilder result, int count)
        {
            if (result.Length > 0)
                result.AppendLine();
            result.Append(count);
        }

        public static string process_string(string text)
        {
            string[] lines = text.Split(new[] { "\r\n", "\r", "\n" }, StringSplitOptions.None);
            int length = lines.Length;
            if (lines[length - 1].Length == 0)
                length--;

            StringBuilder result = new StringBuilder();
            for (int i = 0; i < length; i++)
            {
                string[] words = lines[i].Split(' ', StringSplitOptions.RemoveEmptyEntries);
                append_count(result, words.Length);
            }
            return result.ToString();
        }

        public static string process_chars(string text)
        {
            StringBuilder result = new StringBuilder();
            bool insideWord = false;
            int count = 0;
            for (int i = 0; i < text.Length; i++)
            {
                char c = text[i];
                if (c == '\r' || c == '\n')
                {
                    append_count(result, count);
                    count = 0;
                    insideWord = false;
                    if (c == '\r' && i + 1 < text.Length && text[i + 1] == '\n')
                        i++;
                }
                else if (c == ' ')
                    insideWord = false;
                else if (!insideWord)
                {
                    count++;
                    insideWord = true;
                }
            }
            if (text.Length > 0 && text[text.Length - 1] != '\r' && text[text.Length - 1] != '\n')
                append_count(result, count);
            return result.ToString();
        }

        public static string process_stream(string text)
        {
            UTF8Encoding encoding = new UTF8Encoding(false);
            using MemoryStream memory = new MemoryStream(encoding.GetBytes(text));
            using StreamReader memrdr = new StreamReader(memory, encoding, false);
            StringBuilder result = new StringBuilder();
            int count = 0;
            bool insideWord = false;
            bool hasLine = false;

            int c;
            while ((c = memrdr.Read()) != -1)
            {
                if (c == '\r' || c == '\n')
                {
                    if (c == '\r' && memrdr.Peek() == '\n')
                        memrdr.Read();
                    append_count(result, count);
                    count = 0;
                    insideWord = false;
                    hasLine = false;
                }
                else
                {
                    hasLine = true;
                    if (c == ' ')
                        insideWord = false;
                    else if (!insideWord)
                    {
                        insideWord = true;
                        count++;
                    }
                }
            }
            if (hasLine)
                append_count(result, count);
            return result.ToString();
        }
    }
}
