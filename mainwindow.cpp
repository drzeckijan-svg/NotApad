#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QFile>
#include <QFileDialog>
#include <QMessageBox>
#include <QString>
#include <QPrinter>
#include <QPrintDialog>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
        this->setCentralWidget(ui->plainTextEdit_object);
}   //end of constructor

MainWindow::~MainWindow()
{
    delete ui;
}


void MainWindow::on_actionQuit_triggered()
{
    QApplication::quit();
}


void MainWindow::on_actionSave_as_triggered()
{
    QString filter = "All Types (*.*) ;; Text Files (*.txt)";
    QString file_name = QFileDialog::getSaveFileName(this,"Save as...",QDir::homePath(),filter);
    QFile file(file_name);   //create file object using QFile
    if (!file.open(QFile::WriteOnly | QFile::Text)) {   //check if file is (not) open (why not isopen?)
        // we will write using this void, therefore Qfile::writeonly
        // and it will be text file: QFile:Text
        QMessageBox::warning(this,"ErroR","File not open");
        return; //do not follow the rest of the code
    }
    QTextStream output(&file);  //create Qtextstream class output object with arg of reference to file
    QString text = ui->plainTextEdit_object->toPlainText(); //create qstring class text object, that has in value text we can enter in the plainTextEdit element
    output << text; // put text into output variable
    file.flush();   // flussh the stream
    file.close();    //  !!!
}


void MainWindow::on_actionOpen_triggered()
{
    //  using QFileDialog:
    QString filter = "All Types (*.*) ;; Text Files (*.txt)";  // creating filter (4th arg) for getOpenFileName finction; use ;; to separate more filters
    QString file_name = QFileDialog::getOpenFileName(this,"Open file",QDir::homePath(),filter);
    QFile file(file_name);   //create file object using QFile

    if (!file.open(QFile::ReadOnly | QFile::Text)) {   //check if file is (not) open (why not isopen?)
        // we will read using this void, therefore Qfile::readonly
        // and it will be text file: QFile:Text
        QMessageBox::warning(this,"ErroR","File not open");
        return; // do not follow the rest of the code
    }
    QTextStream input(&file);  //create Qtextstream class intput object with arg of reference to file
    QString text = input.readAll(); //read all content from the file
    ui->plainTextEdit_object->setPlainText(text);  //place the text into plainTextEdit element
    file.close();   //  !!!
}


void MainWindow::on_actionLine_wrap_toggled(bool arg1)
{
    if (ui->actionLine_wrap->isChecked()) {
    ui->plainTextEdit_object->setLineWrapMode(QPlainTextEdit::WidgetWidth);
    } else {
        ui->plainTextEdit_object->setLineWrapMode(QPlainTextEdit::NoWrap);
    }
}


void MainWindow::on_actionPrint_triggered()
{
    QPrinter printer;   //create a printer object using QPrinter class
    printer.setPrinterName("Default Printer");   //enter your printer name
    QPrintDialog print_dialog (&printer,this);
    if (print_dialog.exec() == QDialog::Rejected) return;   //if print dialog was rejected, just return and exit thic function, else:
    ui->plainTextEdit_object->print(&printer);  //print on the printer
}

