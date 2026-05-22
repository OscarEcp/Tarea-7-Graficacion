#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // Configuración de los widgets de la interfaz.
    ui->luzAzulCheck->setText("Luz Azul");
    ui->materialCombo->addItems({"Material A", "Material B"});
    ui->camaraCombo->addItems({"Frontal", "Lateral", "Superior"});
    ui->shaderCheck->setText("Shader: Iluminación y Textura");

    // Funciones connect para conectar los widgets de la interfza con los métodos de OpenGL.

    connect(ui->luzAzulCheck, &QCheckBox::toggled, ui->openGLWidget, &OpenGLWidget::setLuzAzul);

    connect(ui->materialCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            ui->openGLWidget, &OpenGLWidget::setMaterial);

    connect(ui->camaraCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            ui->openGLWidget, &OpenGLWidget::setCamara);

    connect(ui->sliderRotacion, &QSlider::valueChanged, ui->openGLWidget, &OpenGLWidget::setRotacionY);

    connect(ui->sliderRotacionX, &QSlider::valueChanged, ui->openGLWidget, &OpenGLWidget::setRotacionX);
    connect(ui->shaderCheck, &QCheckBox::toggled, ui->openGLWidget, &OpenGLWidget::setShaderActivado);
}

MainWindow::~MainWindow() {
    delete ui;
}
