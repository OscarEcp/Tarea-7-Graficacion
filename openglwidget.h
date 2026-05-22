#ifndef OPENGLWIDGET_H
#define OPENGLWIDGET_H

#include <QOpenGLWidget>
#include <QOpenGLFunctions>
#include <QOpenGLShaderProgram>
#include <QOpenGLBuffer>
#include <QOpenGLTexture>
#include <QMatrix4x4>

class OpenGLWidget : public QOpenGLWidget, protected QOpenGLFunctions
{
    Q_OBJECT

public:
    explicit OpenGLWidget(QWidget *parent = nullptr);
    ~OpenGLWidget();

public slots:
    // Funciones para conectar los Widgets y puedan ejecutarse.
    void setLuzAzul(bool encendida);
    void setMaterial(int tipo);
    void setCamara(int tipo);
    void setRotacionY(int angulo);
    void setRotacionX(int angulo);
    // Función para controlar la activación del shader.
    void setShaderActivado(bool activado);

protected:
    // Funciones de OpenGL para realizar el renderizado.
    void initializeGL() override;
    void resizeGL(int w, int h) override;
    void paintGL() override;

private:
    QOpenGLShaderProgram *shaderProgram;
    QOpenGLBuffer vbo;
    QOpenGLTexture *textura;
    // Variable para controlar la activavión del Shader.
    bool shaderActivado = true;

    // Variables para manejar las opciones de la escena.
    bool luzAzul = true;
    int materialActual = 0;
    int camaraActual = 0;
    int numVertices = 0;
    float anguloRotacionY = 0.0f;
    float anguloRotacionX = 0.0f;

    QMatrix4x4 matrizProyeccion;
    QMatrix4x4 matrizVista;
    QMatrix4x4 matrizModelo;

    void cargarModeloObj(const QString& ruta);
};

#endif // OPENGLWIDGET_H
