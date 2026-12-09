function showError(field, errorId, message) {
    document.getElementById(errorId).innerText = message;
    field.classList.toggle("invalid", message !== "");
}

var newForm = document.getElementById("register_form");

newForm.onsubmit = function (event) {
    event.preventDefault();

    var newName = document.getElementById("name");
    var newPassword = document.getElementsByClassName("password_input");
    var newEmail = document.getElementById("email");
    var agreement = document.getElementById("agreement");
    var emailPattern = /^[^<>()[\]\\.,;:\s@"]+(\.[^<>()[\]\\.,;:\s@"]+)*@([a-z0-9-]+\.)+[a-z]{2,}$/i;

    var nameError = "";
    var passwordError = "";
    var repeatError = "";
    var emailError = "";
    var agreementError = "";

    if (newName.value.trim() === "" || newName.value.length > 20) {
        nameError = "Введите имя длиной от 1 до 20 символов.";
    }

    if (newPassword[0].value.trim() === "") {
        passwordError = "Введите пароль.";
    } else if (newPassword[0].value !== newPassword[1].value) {
        repeatError = "Пароли не совпадают.";
    }

    if (!emailPattern.test(newEmail.value.trim())) {
        emailError = "Введите правильную электронную почту.";
    }

    if (!agreement.checked) {
        agreementError = "Подтвердите согласие с условиями регистрации.";
    }

    showError(newName, "name_error", nameError);
    showError(newPassword[0], "password_error", passwordError);
    showError(newPassword[1], "repeat_error", repeatError);
    showError(newEmail, "email_error", emailError);
    showError(agreement, "agreement_error", agreementError);

    if (!nameError && !passwordError && !repeatError && !emailError && !agreementError) {
        alert("Форма отправлена.");
    }
};
