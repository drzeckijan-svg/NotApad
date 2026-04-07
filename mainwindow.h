#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:

    void on_actionQuit_triggered();

    void on_actionSave_as_triggered();

    void on_actionOpen_triggered();

    void on_actionLine_wrap_toggled(bool arg1);

    void on_actionPrint_triggered();

private:
    Ui::MainWindow *ui;
};
#endif // MAINWINDOW_H
