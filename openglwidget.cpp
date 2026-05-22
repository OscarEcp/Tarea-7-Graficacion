#include "openglwidget.h"
#include <QCoreApplication>
#include <QDir>
#include <QPainter>
#include <QFile>
#include <QTextStream>
#include <cmath>
#include <algorithm>
#include <QCoreApplication>
#include <QDebug>

OpenGLWidget::OpenGLWidget(QWidget *parent)
    : QOpenGLWidget(parent) {}

OpenGLWidget::~OpenGLWidget() {
    makeCurrent();
    delete textura;
    delete shaderProgram;
    vbo.destroy();
    doneCurrent();
}

void OpenGLWidget::initializeGL() {

    initializeOpenGLFunctions();
    // Se inicia el Z Buffer por hardware.
    glEnable(GL_DEPTH_TEST);

    QString rutaExe = QCoreApplication::applicationDirPath();
    qDebug() << "1. Se estan buscando los archivos en:" << rutaExe;

    // Cargar Textura.
    textura = new QOpenGLTexture(QImage(rutaExe + QDir::separator() + "marmol.jpg").flipped(Qt::Vertical));

    // Compilar los Shaders.

    shaderProgram = new QOpenGLShaderProgram();
    if (!shaderProgram->addShaderFromSourceFile(QOpenGLShader::Vertex, rutaExe + QDir::separator() + "shader.vert")) {
        qDebug() << "ERROR VERTEX SHADER:" << shaderProgram->log();
    }
    if (!shaderProgram->addShaderFromSourceFile(QOpenGLShader::Fragment, rutaExe + QDir::separator() + "shader.frag")) {
        qDebug() << "ERROR FRAGMENT SHADER:" << shaderProgram->log();
    }
    if (!shaderProgram->link()) {
        qDebug() << "ERROR AL VINCULAR SHADERS:" << shaderProgram->log();
    } else {
        qDebug() << "2. Shaders compilados con exito.";
    }

    // Se preparar el Buffer (VBO).
    vbo.create();
    vbo.bind();

    // Se llama a la función para cargar el modelo obj y aplanar los datos.
    cargarModeloObj(rutaExe + QDir::separator() + "bunny.obj");

    shaderProgram->bind();

    // Se indican las instrucciones para que OpenGl pueda leer los arreglos de números.
    int stride = 8 * sizeof(float);
    shaderProgram->setAttributeBuffer(0, GL_FLOAT, 0, 3, stride); // Posición
    shaderProgram->enableAttributeArray(0);
    shaderProgram->setAttributeBuffer(1, GL_FLOAT, 3 * sizeof(float), 3, stride); // Normal
    shaderProgram->enableAttributeArray(1);
    shaderProgram->setAttributeBuffer(2, GL_FLOAT, 6 * sizeof(float), 2, stride); // UV
    shaderProgram->enableAttributeArray(2);

    shaderProgram->release();
    vbo.release();
}

void OpenGLWidget::resizeGL(int w, int h) {
    matrizProyeccion.setToIdentity();
    matrizProyeccion.perspective(45.0f, float(w)/float(h), 0.1f, 1000.0f);
}

void OpenGLWidget::paintGL() {
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    //glClearColor(0.2f, 0.2f, 0.2f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    shaderProgram->bind();
    textura->bind();

    // Configuración de la vista de cámara según los widgets.

    matrizVista.setToIdentity();
    matrizModelo.setToIdentity();
    // Rotaciones del modelo sobre ejes x, y.
    matrizModelo.rotate(anguloRotacionX, 1.0f, 0.0f, 0.0f);
    matrizModelo.rotate(anguloRotacionY, 0.0f, 1.0f, 0.0f);
    // Selección de las vistas de cámaras.
    QVector3D posCamara;
    if (camaraActual == 0) posCamara = QVector3D(0, 0, 100); // Frontal
    else if (camaraActual == 1) posCamara = QVector3D(100, 50, 50); // Lateral
    else posCamara = QVector3D(0, 100, 50); // Superior
    matrizVista.lookAt(posCamara, QVector3D(0,0,0), QVector3D(0,1,0));

    // Se mandan los datos a la GPU.
    shaderProgram->setUniformValue("matrizProyeccion", matrizProyeccion);
    shaderProgram->setUniformValue("matrizVista", matrizVista);
    shaderProgram->setUniformValue("matrizModelo", matrizModelo);
    shaderProgram->setUniformValue("posCamara", posCamara);
    shaderProgram->setUniformValue("luzAzulActiva", luzAzul);
    shaderProgram->setUniformValue("materialActivo", materialActual);
    // Se manda el estado del Shader a la GPU.
    shaderProgram->setUniformValue("usarShaderCompleto", shaderActivado);

    // Se dibuja la escena.
    vbo.bind();
    glDrawArrays(GL_TRIANGLES, 0, numVertices);
    vbo.release();

    shaderProgram->release();
}


void OpenGLWidget::cargarModeloObj(const QString& ruta) {

    QFile archivo(ruta);
    if (!archivo.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qDebug() << "ERROR: No se pudo abrir el archivo OBJ en la ruta:" << ruta;
        return;
    }

    QVector<QVector3D> vTemp;
    QVector<QVector2D> uvTemp;
    QVector<QVector3D> nTemp;
    QTextStream in(&archivo);

    // Variables para normalizar y encontrar la Bounding Box.
    float minX = INFINITY, maxX = -INFINITY;
    float minY = INFINITY, maxY = -INFINITY;
    float minZ = INFINITY, maxZ = -INFINITY;

    // Estructura temporal para construir las caras antes de aplanarlas.
    struct TempVert { QVector3D p, n; QVector2D uv; };
    QVector<TempVert> verticesIntermedios;

    while (!in.atEnd()) {

        QString linea = in.readLine().trimmed();
        QStringList p = linea.split(' ', Qt::SkipEmptyParts);
        if (p.isEmpty() || p[0] == "#") continue;

        if (p[0] == "v") {
            float x = p[1].toFloat(), y = p[2].toFloat(), z = p[3].toFloat();
            vTemp.append(QVector3D(x, y, z));
            // Actualizar límites para la Bounding Box
            if (x < minX) minX = x; if (x > maxX) maxX = x;
            if (y < minY) minY = y; if (y > maxY) maxY = y;
            if (z < minZ) minZ = z; if (z > maxZ) maxZ = z;
        }
        else if (p[0] == "vt") uvTemp.append(QVector2D(p[1].toFloat(), p[2].toFloat()));
        else if (p[0] == "vn") nTemp.append(QVector3D(p[1].toFloat(), p[2].toFloat(), p[3].toFloat()));
        else if (p[0] == "f" && p.size() >= 4) {
            TempVert tri[3];
            for (int i = 0; i < 3; ++i) {
                QStringList indices = p[i+1].split('/');

                // Extraer vértice.
                int vIdx = indices[0].toInt() - 1;
                tri[i].p = (vIdx >= 0 && vIdx < vTemp.size()) ? vTemp[vIdx] : QVector3D(0,0,0);

                // Extraer UV.
                if (indices.size() > 1 && !indices[1].isEmpty()) {
                    int uvIdx = indices[1].toInt() - 1;
                    tri[i].uv = (uvIdx >= 0 && uvIdx < uvTemp.size()) ? uvTemp[uvIdx] : QVector2D(0,0);
                } else tri[i].uv = QVector2D(0,0);

                // Extraer Normal
                if (indices.size() > 2 && !indices[2].isEmpty()) {
                    int nIdx = indices[2].toInt() - 1;
                    tri[i].n = (nIdx >= 0 && nIdx < nTemp.size()) ? nTemp[nIdx] : QVector3D(0,0,0);
                } else tri[i].n = QVector3D(0,0,0);
            }

            // Calcular normales en caso de que el archivo no las tenga.
            if (tri[0].n.isNull()) {
                QVector3D borde1 = tri[1].p - tri[0].p;
                QVector3D borde2 = tri[2].p - tri[0].p;
                QVector3D normalCalc = QVector3D::crossProduct(borde1, borde2).normalized();
                tri[0].n = tri[1].n = tri[2].n = normalCalc;
            }

            // Guardar en la lista temporal.
            verticesIntermedios.append(tri[0]);
            verticesIntermedios.append(tri[1]);
            verticesIntermedios.append(tri[2]);
        }
    }

    // Aplanado y normalización de los valores.
    float cX = (minX + maxX) / 2.0f, cY = (minY + maxY) / 2.0f, cZ = (minZ + maxZ) / 2.0f;
    float maxDim = std::max({maxX - minX, maxY - minY, maxZ - minZ});
    float escala = 40.0f / (maxDim == 0 ? 1 : maxDim);

    QVector<float> datosVertices;

    for (int i = 0; i < verticesIntermedios.size(); ++i) {
        TempVert v = verticesIntermedios[i];

        // Centrar y escalar el modelo para poder verlo correctamente.
        float finalX = (v.p.x() - cX) * escala;
        float finalY = (v.p.y() - cY) * escala;
        float finalZ = (v.p.z() - cZ) * escala;

        // Se realiza un mapeo esférico para aplicar textura.
        float finalU = v.uv.x(), finalV = v.uv.y();

        if (finalU == 0.0f && finalV == 0.0f) {
            QVector3D dir = QVector3D(finalX, finalY, finalZ).normalized();
            finalU = 0.5f + (std::atan2(dir.z(), dir.x()) / (2.0f * M_PI));
            finalV = 0.5f - (std::asin(dir.y()) / M_PI);
        }

        // Se aplanan los datos. 8 valores por cada vértice (x,y,z, nx, ny, nz, u, v).
        datosVertices.append(finalX);
        datosVertices.append(finalY);
        datosVertices.append(finalZ);
        datosVertices.append(v.n.x());
        datosVertices.append(v.n.y());
        datosVertices.append(v.n.z());
        datosVertices.append(finalU);
        datosVertices.append(finalV);
    }

    // Se carga el bloque de memoria hacia la tarjeta gráfica.
    numVertices = datosVertices.size() / 8;
    qDebug() << "3. Modelo cargado exitosamente. Total de vertices:" << numVertices;
    vbo.allocate(datosVertices.constData(), datosVertices.size() * sizeof(float));
}


// Manejo de los ajustes e la escena.

void OpenGLWidget::setLuzAzul(bool encendida) { luzAzul = encendida; update(); }
void OpenGLWidget::setMaterial(int tipo) { materialActual = tipo; update(); }
void OpenGLWidget::setCamara(int tipo) { camaraActual = tipo; update(); }

void OpenGLWidget::setRotacionY(int angulo) {
    anguloRotacionY = (float)angulo;
    update();
}

void OpenGLWidget::setRotacionX(int angulo) {
    anguloRotacionX = (float)angulo;
    update();
}

// Función para la activación del Shader.

void OpenGLWidget::setShaderActivado(bool activado){
    shaderActivado = activado;
    update();
}

