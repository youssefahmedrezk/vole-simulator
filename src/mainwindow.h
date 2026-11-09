#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTableWidget>
#include <QLineEdit>
#include <QTextEdit>
#include <QPushButton>
#include <QRadioButton>
#include <QLabel>
#include <QTimer>

#include "CPU.h"
#include "Memory.h"
#include "RegisterFile.h"
#include "ALU.h"
#include "Screen.h"
#include "ProgramLoader.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override = default;

private slots:
    void handleRun();
    void handleStep();
    void handleStop();
    void handleReset();
    void handleStoreInMemory();
    void handleLoadFile();
    void executeStep();

private:
    void setupUI();
    void applyDarkTheme();
    void updateTables();
    void updateCPUState();

    // Machine Core
    CPU cpu;
    Memory memory;
    RegisterFile regFile;
    ALU alu;
    Screen screen;
    ProgramLoader programLoader;

    // GUI Components
    QLineEdit *pcLineEdit;
    QPushButton *btnRun;
    QPushButton *btnStep;
    QPushButton *btnStop;
    QPushButton *btnLoadFile;
    QPushButton *btnReset;

    QLineEdit *screenDisplay;

    QLineEdit *startAddressInput;
    QTextEdit *contentInput;
    QRadioButton *radioHex;
    QRadioButton *radioDec;
    QRadioButton *radioBin;
    QPushButton *btnStore;

    QTableWidget *registersTable;
    QTableWidget *memoryTable;

    QTimer *runTimer;
};

#endif // MAINWINDOW_H