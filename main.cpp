#include <QApplication>
#include <QWidget>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QDoubleValidator>
#include <QVBoxLayout>
#include <QMessageBox>
#include <QLocale>
#include <QString>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    QWidget window;
    window.setWindowTitle("Розрахунок податку");

    auto *amountLabel = new QLabel("Сума:");
    auto *amountInput = new QLineEdit;
    amountInput->setPlaceholderText("Наприклад: 30000");

    auto *taxLabel = new QLabel("Відсоток податку:");
    auto *taxInput = new QLineEdit;
    taxInput->setPlaceholderText("Наприклад: 20");

    auto *amountValidator =
        new QDoubleValidator(0.0, 1000000000.0, 2, amountInput);

    auto *taxValidator =
        new QDoubleValidator(0.0, 100.0, 2, taxInput);

    amountValidator->setLocale(QLocale::English);
    taxValidator->setLocale(QLocale::English);

    amountInput->setValidator(amountValidator);
    taxInput->setValidator(taxValidator);

    auto *calculateButton = new QPushButton("Розрахувати");
    auto *resultLabel = new QLabel("Сума податку: —");

    auto *layout = new QVBoxLayout;
    layout->addWidget(amountLabel);
    layout->addWidget(amountInput);
    layout->addWidget(taxLabel);
    layout->addWidget(taxInput);
    layout->addWidget(calculateButton);
    layout->addWidget(resultLabel);

    window.setLayout(layout);

    QObject::connect(calculateButton, &QPushButton::clicked, [&]() {
        bool amountOk = false;
        bool taxOk = false;

        double amount = amountInput->text().toDouble(&amountOk);
        double taxPercent = taxInput->text().toDouble(&taxOk);

        if (!amountOk || !taxOk) {
            QMessageBox::warning(
                &window,
                "Помилка введення",
                "Введи коректні числові значення."
            );
            return;
        }

        if (amount < 0 || taxPercent < 0 || taxPercent > 100) {
            QMessageBox::warning(
                &window,
                "Помилка введення",
                "Сума має бути невід’ємною, а податок — від 0 до 100%."
            );
            return;
        }

        double taxAmount = amount * taxPercent / 100.0;

        resultLabel->setText(
            QString("Сума податку: %1").arg(taxAmount, 0, 'f', 2)
        );
    });

    window.show();

    return app.exec();
}
