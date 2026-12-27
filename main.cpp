#include <QApplication>
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QLabel>
#include <QPushButton>
#include <QMessageBox>
#include <QPainter>
#include <QVector>
#include <QString>
#include <QRandomGenerator>

// Custom widget to draw the Hangman gallows and figure
class HangmanCanvas : public QWidget {
    int wrongCount = 0;
public:
    HangmanCanvas(QWidget *parent = nullptr) : QWidget(parent) {
        setMinimumSize(220, 220);
    }
    void setWrongCount(int count) {
        wrongCount = count;
        update();
    }
protected:
    void paintEvent(QPaintEvent *) override {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);
        p.setPen(QPen(Qt::black, 4));

        // Gallows
        p.drawLine(30, 200, 150, 200); // base
        p.drawLine(60, 200, 60, 30);   // pole
        p.drawLine(60, 30, 130, 30);   // top beam
        p.drawLine(130, 30, 130, 55);  // rope

        p.setPen(QPen(Qt::darkRed, 3));
        if (wrongCount >= 1) p.drawEllipse(112, 55, 36, 36); // head
        if (wrongCount >= 2) p.drawLine(130, 91, 130, 145);  // body
        if (wrongCount >= 3) p.drawLine(130, 105, 100, 128); // left arm
        if (wrongCount >= 4) p.drawLine(130, 105, 160, 128); // right arm
        if (wrongCount >= 5) p.drawLine(130, 145, 105, 180); // left leg
        if (wrongCount >= 6) p.drawLine(130, 145, 155, 180); // right leg
    }
};

class HangmanWindow : public QWidget {
    QVector<QString> words = {
        "COMPUTER", "PROGRAMMING", "ALGORITHM", "INTERFACE",
        "KEYBOARD", "ROBOTICS", "SOFTWARE", "VARIABLE",
        "COMPILER", "DATABASE", "NETWORK", "SECURITY"
    };
    QString secretWord;
    QString guessedState;
    int wrongGuesses = 0;
    const int maxWrong = 6;

    HangmanCanvas *canvas;
    QLabel *wordLabel;
    QLabel *statusLabel;
    QVector<QPushButton*> letterButtons;

public:
    HangmanWindow(QWidget *parent = nullptr) : QWidget(parent) {
        setWindowTitle("Hangman Game - C++ Qt GUI");
        resize(500, 480);

        auto *mainLayout = new QVBoxLayout(this);

        // Top section: Canvas + Word display
        auto *topLayout = new QHBoxLayout();
        canvas = new HangmanCanvas();
        topLayout->addWidget(canvas, 0, Qt::AlignCenter);

        auto *infoLayout = new QVBoxLayout();
        statusLabel = new QLabel("Lives left: 6");
        statusLabel->setStyleSheet("font-size: 18px; font-weight: bold; color: #333;");
        wordLabel = new QLabel();
        wordLabel->setStyleSheet("font-size: 26px; font-weight: bold; letter-spacing: 6px; color: #0055aa;");
        wordLabel->setAlignment(Qt::AlignCenter);

        auto *resetBtn = new QPushButton("New Game");
        resetBtn->setStyleSheet("font-size: 14px; padding: 8px;");
        connect(resetBtn, &QPushButton::clicked, this, &HangmanWindow::startNewGame);

        infoLayout->addStretch();
        infoLayout->addWidget(statusLabel, 0, Qt::AlignCenter);
        infoLayout->addSpacing(20);
        infoLayout->addWidget(wordLabel, 0, Qt::AlignCenter);
        infoLayout->addSpacing(20);
        infoLayout->addWidget(resetBtn, 0, Qt::AlignCenter);
        infoLayout->addStretch();

        topLayout->addLayout(infoLayout, 1);
        mainLayout->addLayout(topLayout);

        // Keyboard A-Z
        auto *grid = new QGridLayout();
        for (int i = 0; i < 26; ++i) {
            QChar ch('A' + i);
            auto *btn = new QPushButton(QString(ch));
            btn->setFixedSize(44, 44);
            btn->setStyleSheet("font-size: 15px; font-weight: bold;");
            connect(btn, &QPushButton::clicked, this, [this, btn, ch]() {
                handleGuess(ch, btn);
            });
            grid->addWidget(btn, i / 7, i % 7);
            letterButtons.append(btn);
        }
        mainLayout->addLayout(grid);

        startNewGame();
    }

    void startNewGame() {
        int idx = QRandomGenerator::global()->bounded(words.size());
        secretWord = words[idx];
        guessedState = QString(secretWord.length(), '_');
        wrongGuesses = 0;

        canvas->setWrongCount(0);
        updateLabels();

        for (auto *btn : letterButtons) {
            btn->setEnabled(true);
            btn->setStyleSheet("font-size: 15px; font-weight: bold;");
        }
    }

    void updateLabels() {
        QString spaced;
        for (QChar c : guessedState) {
            spaced += c;
            spaced += ' ';
        }
        wordLabel->setText(spaced.trimmed());
        statusLabel->setText(QString("Lives left: %1 / %2").arg(maxWrong - wrongGuesses).arg(maxWrong));
    }

    void handleGuess(QChar ch, QPushButton *btn) {
        btn->setEnabled(false);
        bool found = false;

        for (int i = 0; i < secretWord.length(); ++i) {
            if (secretWord[i] == ch) {
                guessedState[i] = ch;
                found = true;
            }
        }

        if (found) {
            btn->setStyleSheet("font-size: 15px; font-weight: bold; background-color: #b6f2b6;");
        } else {
            wrongGuesses++;
            canvas->setWrongCount(wrongGuesses);
            btn->setStyleSheet("font-size: 15px; font-weight: bold; background-color: #f7b2b2;");
        }

        updateLabels();

        if (!guessedState.contains('_')) {
            QMessageBox::information(this, "You Win!", "Congratulations! You guessed: " + secretWord);
            startNewGame();
        } else if (wrongGuesses >= maxWrong) {
            QMessageBox::warning(this, "Game Over", "You ran out of lives!\nThe word was: " + secretWord);
            startNewGame();
        }
    }
};

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    HangmanWindow w;
    w.show();
    return app.exec();
}