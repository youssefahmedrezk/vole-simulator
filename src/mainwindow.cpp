#include "MainWindow.h"
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QGridLayout>
#include <QHeaderView>
#include <QAbstractItemView>
#include <QFileDialog>
#include <QMessageBox>
#include <QGroupBox>
#include <QStringList>
#include <QString>
#include <QChar>
#include <QVector>
#include <QRegularExpression>
#include <QTableWidgetItem>

// ---------- small helpers ----------
static QString toHex2(int v) {
    return QString("%1").arg(v & 0xFF, 2, 16, QChar('0')).toUpper();
}

static QString toBin8(int v) {
    return QString("%1").arg(v & 0xFF, 8, 2, QChar('0'));
}

static void setCell(QTableWidget *t, int row, int col, const QString &text) {
    QTableWidgetItem *item = t->item(row, col);
    if (!item) {
        item = new QTableWidgetItem(text);
        item->setTextAlignment(Qt::AlignCenter);
        t->setItem(row, col, item);
    } else {
        item->setText(text);
    }
}

// ---------- constructor ----------
MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    setupUI();
    applyDarkTheme();

    runTimer = new QTimer(this);
    connect(runTimer, &QTimer::timeout, this, &MainWindow::executeStep);

    updateTables();
    updateCPUState();
}

void MainWindow::setupUI() {
    setWindowTitle("Machine Language Simulator");
    resize(1200, 750);

    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);

    // Header Title
    QLabel *titleLabel = new QLabel("Machine Language", this);
    titleLabel->setAlignment(Qt::AlignCenter);
    titleLabel->setStyleSheet("font-size: 24px; font-weight: bold; color: #4D96FF; margin-top: 5px;");

    QLabel *subtitleLabel = new QLabel("Simulator for a simple machine language instruction set described in the book \"Computer Science: An Overview\"", this);
    subtitleLabel->setAlignment(Qt::AlignCenter);
    subtitleLabel->setStyleSheet("font-size: 13px; color: #8F9BBA; margin-bottom: 10px;");

    mainLayout->addWidget(titleLabel);
    mainLayout->addWidget(subtitleLabel);

    QHBoxLayout *contentLayout = new QHBoxLayout();

    // ================= LEFT PANEL =================
    QVBoxLayout *leftLayout = new QVBoxLayout();

    // 1. Execution Group
    QGroupBox *execGroup = new QGroupBox("Execution", this);
    QVBoxLayout *execLayout = new QVBoxLayout(execGroup);

    QLabel *counterLabel = new QLabel("Counter (PC):", this);
    pcLineEdit = new QLineEdit("00", this);
    pcLineEdit->setReadOnly(true);

    QHBoxLayout *btnLayout = new QHBoxLayout();
    btnRun = new QPushButton("Run", this);
    btnStep = new QPushButton("Step", this);
    btnStop = new QPushButton("Stop", this);
    btnLoadFile = new QPushButton("Load File", this);
    btnReset = new QPushButton("Reset", this);

    btnLayout->addWidget(btnRun);
    btnLayout->addWidget(btnStep);
    btnLayout->addWidget(btnStop);
    btnLayout->addWidget(btnLoadFile);
    btnLayout->addWidget(btnReset);

    execLayout->addWidget(counterLabel);
    execLayout->addWidget(pcLineEdit);
    execLayout->addLayout(btnLayout);

    // 2. Screen Display Group
    QGroupBox *screenGroup = new QGroupBox("Screen", this);
    QVBoxLayout *screenLayout = new QVBoxLayout(screenGroup);
    QLabel *screenSubLabel = new QLabel("Values written to the screen address (decimal)", this);
    screenDisplay = new QLineEdit(this);
    screenDisplay->setReadOnly(true);
    screenLayout->addWidget(screenSubLabel);
    screenLayout->addWidget(screenDisplay);

    // 3. Store in Memory Group
    QGroupBox *storeGroup = new QGroupBox("Store in Memory", this);
    QVBoxLayout *storeLayout = new QVBoxLayout(storeGroup);

    QLabel *startAddrLabel = new QLabel("Start Address (Hex, e.g., 00):", this);
    startAddressInput = new QLineEdit("00", this);

    QLabel *contentLabel = new QLabel("Content (Instructions / Bytes):", this);
    contentInput = new QTextEdit(this);
    contentInput->setPlaceholderText("2145\n3100\nC000");

    QHBoxLayout *radioLayout = new QHBoxLayout();
    radioBin = new QRadioButton("Binary", this);
    radioDec = new QRadioButton("Decimal", this);
    radioHex = new QRadioButton("Hexadecimal", this);
    radioHex->setChecked(true);

    radioLayout->addWidget(radioBin);
    radioLayout->addWidget(radioDec);
    radioLayout->addWidget(radioHex);

    btnStore = new QPushButton("Store", this);

    storeLayout->addWidget(startAddrLabel);
    storeLayout->addWidget(startAddressInput);
    storeLayout->addWidget(contentLabel);
    storeLayout->addWidget(contentInput);
    storeLayout->addLayout(radioLayout);
    storeLayout->addWidget(btnStore);

    leftLayout->addWidget(execGroup);
    leftLayout->addWidget(screenGroup);
    leftLayout->addWidget(storeGroup);

    // ================= RIGHT PANEL =================
    QHBoxLayout *tablesLayout = new QHBoxLayout();

    // Registers Table
    QVBoxLayout *regLayout = new QVBoxLayout();
    QLabel *regTitle = new QLabel("Registers (CPU)", this);
    regTitle->setAlignment(Qt::AlignCenter);
    regTitle->setStyleSheet("font-weight: bold; font-size: 14px; color: #FFFFFF;");

    registersTable = new QTableWidget(16, 3, this);
    registersTable->setHorizontalHeaderLabels({"Address", "Binary", "Hexadecimal"});
    registersTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    registersTable->verticalHeader()->setVisible(false);
    registersTable->setEditTriggers(QAbstractItemView::NoEditTriggers);

    for (int i = 0; i < 16; ++i) {
        setCell(registersTable, i, 0, QString::number(i, 16).toUpper());
    }
    regLayout->addWidget(regTitle);
    regLayout->addWidget(registersTable);

    // Main Memory Table
    QVBoxLayout *memLayout = new QVBoxLayout();
    QLabel *memTitle = new QLabel("Memory", this);
    memTitle->setAlignment(Qt::AlignCenter);
    memTitle->setStyleSheet("font-weight: bold; font-size: 14px; color: #FFFFFF;");

    memoryTable = new QTableWidget(256, 3, this);
    memoryTable->setHorizontalHeaderLabels({"Address", "Binary", "Hexadecimal"});
    memoryTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    memoryTable->verticalHeader()->setVisible(false);
    memoryTable->setEditTriggers(QAbstractItemView::NoEditTriggers);

    for (int i = 0; i < 256; ++i) {
        setCell(memoryTable, i, 0, toHex2(i));
    }
    memLayout->addWidget(memTitle);
    memLayout->addWidget(memoryTable);

    tablesLayout->addLayout(regLayout);
    tablesLayout->addLayout(memLayout);

    contentLayout->addLayout(leftLayout, 1);
    contentLayout->addLayout(tablesLayout, 2);

    mainLayout->addLayout(contentLayout);

    // Connect Signal/Slots
    connect(btnRun, &QPushButton::clicked, this, &MainWindow::handleRun);
    connect(btnStep, &QPushButton::clicked, this, &MainWindow::handleStep);
    connect(btnStop, &QPushButton::clicked, this, &MainWindow::handleStop);
    connect(btnLoadFile, &QPushButton::clicked, this, &MainWindow::handleLoadFile);
    connect(btnReset, &QPushButton::clicked, this, &MainWindow::handleReset);
    connect(btnStore, &QPushButton::clicked, this, &MainWindow::handleStoreInMemory);
}

void MainWindow::applyDarkTheme() {
    QString style = R"(
        QMainWindow {
            background-color: #0B132B;
        }
        QGroupBox {
            color: #FFFFFF;
            font-weight: bold;
            border: 1px solid #1C2541;
            border-radius: 6px;
            margin-top: 12px;
            padding-top: 10px;
            background-color: #111A33;
        }
        QGroupBox::title {
            subcontrol-origin: margin;
            subcontrol-position: top left;
            padding: 0 5px;
            color: #4D96FF;
        }
        QLabel {
            color: #A0AABF;
        }
        QLineEdit, QTextEdit {
            background-color: #1C2541;
            color: #FFFFFF;
            border: 1px solid #3A506B;
            border-radius: 4px;
            padding: 4px;
            font-family: "Courier New", monospace;
        }
        QPushButton {
            background-color: #1B4965;
            color: #FFFFFF;
            border: none;
            border-radius: 4px;
            padding: 6px 12px;
            font-weight: bold;
        }
        QPushButton:hover {
            background-color: #62B6CB;
        }
        QRadioButton {
            color: #FFFFFF;
        }
        QTableWidget {
            background-color: #111A33;
            color: #FFFFFF;
            gridline-color: #1C2541;
            border: 1px solid #1C2541;
            font-family: "Courier New", monospace;
        }
        QHeaderView::section {
            background-color: #1C2541;
            color: #4D96FF;
            font-weight: bold;
            border: 1px solid #0B132B;
            padding: 4px;
        }
    )";
    setStyleSheet(style);
}

// ---------- display updates ----------
void MainWindow::updateTables() {
    for (int i = 0; i < 16; ++i) {
        int val = regFile.getRegister(i);
        setCell(registersTable, i, 1, toBin8(val));
        setCell(registersTable, i, 2, toHex2(val));
    }

    for (int i = 0; i < 256; ++i) {
        int val = memory.read(i);
        setCell(memoryTable, i, 1, toBin8(val));
        setCell(memoryTable, i, 2, toHex2(val));
    }

    QString screenText;
    for (int byte : screen.getBuffer()) {
        screenText += QString::number(byte & 0xFF) + " ";
    }
    screenDisplay->setText(screenText.trimmed());
}

void MainWindow::updateCPUState() {
    pcLineEdit->setText(toHex2(cpu.getPC()));
}

// ---------- execution ----------
void MainWindow::executeStep() {
    if (cpu.isHalted()) {
        runTimer->stop();
        QMessageBox::information(this, "Halted",
                                 "The program has finished. Load a program or store new instructions to run again.");
        return;
    }

    cpu.step(memory, regFile, alu, screen);
    updateTables();
    updateCPUState();

    if (cpu.isHalted()) {
        runTimer->stop();
        QMessageBox::information(this, "Halted",
                                 "Program execution completed (halt instruction, invalid instruction, or end of memory).");
    }
}

void MainWindow::handleRun() {
    if (cpu.isHalted()) {
        QMessageBox::information(this, "Halted",
                                 "The program has finished. Load a program or store new instructions to run again.");
        return;
    }
    runTimer->start(100);
}

void MainWindow::handleStep() {
    runTimer->stop();
    executeStep();
}

void MainWindow::handleStop() {
    // Only pause. Do NOT halt the CPU, otherwise Run/Step can never continue.
    runTimer->stop();
}

void MainWindow::handleReset() {
    // Clears CPU (PC=00, not halted), registers and screen. Memory is kept so the program stays loaded.
    runTimer->stop();
    cpu.reset();
    regFile.reset();
    screen.clear();
    updateTables();
    updateCPUState();
}

void MainWindow::handleLoadFile() {
    runTimer->stop();

    QString fileName = QFileDialog::getOpenFileName(this, "Open Program File", "",
                                                    "Text Files (*.txt);;All Files (*)");
    if (fileName.isEmpty()) return;

    bool ok = false;
    int startAddr = startAddressInput->text().trimmed().toInt(&ok, 16);
    if (!ok || startAddr < 0 || startAddr > 254 || startAddr % 2 != 0) {
        QMessageBox::warning(this, "Error",
                             "Invalid Start Address! Must be an even hexadecimal number (00-FE).");
        return;
    }

    // The loader validates the whole file before writing, so a bad file
    // leaves memory untouched.
    LoadResult res = programLoader.loadProgram(fileName.toStdString(), startAddr, memory);
    if (!res.success) {
        QMessageBox::critical(this, "Error", QString::fromStdString(res.errorMessage));
        return;
    }

    cpu.reset();
    cpu.setPC(startAddr);
    screen.clear();

    updateTables();
    updateCPUState();
    QMessageBox::information(this, "Success",
                             QString("Loaded %1 instructions successfully.").arg(res.instructionCount));
}

void MainWindow::handleStoreInMemory() {
    runTimer->stop();

    bool ok = false;
    int startAddr = startAddressInput->text().trimmed().toInt(&ok, 16);
    if (!ok || startAddr < 0 || startAddr > 255) {
        QMessageBox::warning(this, "Error", "Invalid start address! Use hex 00-FF.");
        return;
    }

    // Binary: 8 bits per byte. Hex: 2 digits per byte. Decimal: one byte (0-255) per token.
    // A longer token is split into bytes (e.g. hex "2145" = bytes 21 and 45).
    int base = radioBin->isChecked() ? 2 : (radioDec->isChecked() ? 10 : 16);
    int width = (base == 2) ? 8 : 2;

    QVector<int> bytes;
    const QStringList lines = contentInput->toPlainText()
                                  .split(QRegularExpression("[\\r\\n]+"), Qt::SkipEmptyParts);

    for (const QString &rawLine : lines) {
        int semi = rawLine.indexOf(';');
        QString line = (semi < 0) ? rawLine : rawLine.left(semi);
        const QStringList tokens = line.split(QRegularExpression("\\s+"), Qt::SkipEmptyParts);

        for (const QString &token : tokens) {
            if (base == 10) {
                int v = token.toInt(&ok, 10);
                if (!ok || v < 0 || v > 255) {
                    QMessageBox::warning(this, "Error",
                                         QString("Invalid decimal byte \"%1\" (must be 0-255).").arg(token));
                    return;
                }
                bytes.append(v);
            } else {
                if (token.size() % width != 0) {
                    QMessageBox::warning(this, "Error",
                                         QString("Invalid value \"%1\": length must be a multiple of %2 digits.")
                                             .arg(token).arg(width));
                    return;
                }
                for (int k = 0; k < token.size(); k += width) {
                    int v = token.mid(k, width).toInt(&ok, base);
                    if (!ok) {
                        QMessageBox::warning(this, "Error",
                                             QString("Invalid digits in \"%1\".").arg(token));
                        return;
                    }
                    bytes.append(v);
                }
            }
        }
    }

    if (bytes.isEmpty()) {
        QMessageBox::warning(this, "Error", "Nothing to store.");
        return;
    }
    if (startAddr + bytes.size() > 256) {
        QMessageBox::warning(this, "Error", "Content does not fit in memory from that address.");
        return;
    }

    for (int i = 0; i < bytes.size(); ++i)
        memory.write(startAddr + i, bytes[i]);

    // Point the CPU at the new code and clear a previous "halted" state,
    // otherwise Run/Step would do nothing after a program has finished.
    cpu.reset();
    cpu.setPC(startAddr);

    updateTables();
    updateCPUState();
}