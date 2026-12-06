//
// Created by gooddamn on 9/26/26.
//

#ifndef ENGINEOPENGLES_APIOPENGL_H
#define ENGINEOPENGLES_APIOPENGL_H

#include "GLES3/gl3.h"
#include <string>
#include "APIVertexAttribute.h"
#include "APIBinderAttribute.h"
#include "APITexture.h"
#include "APIVertexArray.h"
#include "APICullface.h"

class APIOpengl {
private:
    GLenum mFrontFaces[2] {
        GL_CW,
        GL_CCW
    };
    
    GLenum mCullfaceModes[2] {
        GL_BACK,
        GL_FRONT
    };
    
    GLenum mCaps[1] {
        GL_CULL_FACE
    };
    
public:

    static GLuint createShader(
        GLenum type,
        const char* src
    );
    
    GLuint createProgram(
        const char* srcVertex,
        const char* srcFragment
    );
    
    void putTexture(
        GLint uniformTexture,
        APITexture* texture
    );
    
    void drawMesh(
        APIVertexArray* vertexArray,
        GLenum mode
    );
    
    void setModelMatrix(
        GLint uniformLocation,
        float *model
    );
    
    GLint getUniformLocation(
        GLuint program,
        const char* name
    );
    
    void useProgram(
        GLuint program
    );
    
    APIVertexAttribute* createVertexAttributes(
        int* attrs,
        char size
    );
    
    APIBinderAttribute* createBinderAttributes(
        int* attrs,
        char size
    );
    

    APIVertexArray* createVertexArray(
        float* vertices,
        unsigned int verticesSize,
        int* indices,
        unsigned int indicesCount,
        APIVertexAttribute* vertexAttribute
    );
    
    APITexture* createTexture(
        int fileDescriptor
    );
    
    APICullface* createCullface(
        uint8_t mode,
        uint8_t frontFace
    );
    
    void setCullface(
        APICullface* cullface
    );
    
    void setEnabled(
        unsigned short what,
        bool isEnabled
    );
};


#endif //ENGINEOPENGLES_APIOPENGL_H
