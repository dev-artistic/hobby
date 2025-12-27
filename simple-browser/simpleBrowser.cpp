#include <QApplication>
#include <QWebEngineView>
#include <QVBoxLayout>
#include <QLineEdit>
#include <QPushButton>

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    // 1. Create the main window and layout
    QWidget window;
    QVBoxLayout *layout = new QVBoxLayout(&window);

    // 2. Create UI Elements
    QLineEdit *addressBar = new QLineEdit("https://www.google.com");
    QWebEngineView *view = new QWebEngineView();

    // 3. Add elements to layout
    layout->addWidget(addressBar);
    layout->addWidget(view);

    // 4. Logic: When user presses 'Enter', load the URL
    QObject::connect(addressBar, &QLineEdit::returnPressed, [=]() {
        view->setUrl(QUrl(addressBar->text()));
    });

    view->load(QUrl("https://www.google.com"));
    window.show();

    return app.exec();
}