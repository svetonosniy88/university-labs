function playRiddles() {
    var riddles = [
        ["Сидит дед, во сто шуб одет. Кто его раздевает, тот слёзы проливает.", "лук"],
        ["Зимой с неба падает, весной тает. Что это?", "снег"],
        ["Днём светит и греет, а ночью его не видно. Что это?", "солнце"],
        ["Прозрачный и твёрдый, а в тепле становится водой. Что это?", "лёд", "лед"]
    ];
    var correct = 0;

    for (var i = 0; i < riddles.length; i++) {
        var answer = prompt(riddles[i][0]);
        if (answer === null) return;

        answer = answer.trim().toLowerCase();
        if (answer === riddles[i][1] || answer === riddles[i][2]) {
            correct++;
            alert("Правильно!");
        } else {
            alert("Вы не угадали.");
        }
    }

    alert("Правильных ответов: " + correct + " из " + riddles.length + ".");
}

var salaries = {
    Ivan: 30000,
    Anna: 25000,
    Nicolay: 23000
};
var total = 0;

for (var employee in salaries) {
    document.write(employee + ": " + salaries[employee] + "<br>");
    total += salaries[employee];
}
document.write("<p><strong>Итого: " + total + "</strong></p>");

function CalcSqrt(x) {
    return Math.sqrt(x);
}

function showSquareRoot() {
    var input = prompt("Введите число:");
    if (input === null) return;

    var x = Number(input.replace(",", "."));
    if (input.trim() !== "" && isFinite(x) && x >= 0) {
        alert("Квадратный корень: " + CalcSqrt(x));
    } else {
        alert("Введите неотрицательное число.");
    }
}
