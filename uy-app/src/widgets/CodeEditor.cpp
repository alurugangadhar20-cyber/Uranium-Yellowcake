#include "widgets/CodeEditor.h"
#include <QVBoxLayout>
#include <QTextEdit>
#include <QTabWidget>

CodeEditor::CodeEditor(QWidget* parent) : QWidget(parent)
{
    setupUI();
}

void CodeEditor::setupUI()
{
    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    
    QTabWidget* tabWidget = new QTabWidget();
    tabWidget->setObjectName("editorTabs");
    tabWidget->setTabsClosable(true);
    tabWidget->setMovable(true);
    
    QTextEdit* editor1 = new QTextEdit();
    editor1->setObjectName("codeEditor");
    editor1->setPlainText("#include <QApplication>\n#include \"MainWindow.h\"\n\nint main(int argc, char *argv[])\n{\n    QApplication app(argc, argv);\n    MainWindow window;\n    window.show();\n    return app.exec();\n}");
    
    QTextEdit* editor2 = new QTextEdit();
    editor2->setObjectName("codeEditor");
    
    tabWidget->addTab(editor1, "main.cpp");
    tabWidget->addTab(editor2, "App.cpp");
    tabWidget->addTab(new QWidget(), "Login.cpp");
    
    layout->addWidget(tabWidget);
}
