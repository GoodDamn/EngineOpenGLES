package good.damn.wrapper.renderer

import android.opengl.GLES20.GL_BACK
import android.opengl.GLES20.GL_LESS
import android.opengl.GLES20.GL_NO_ERROR
import android.opengl.GLES20.glCullFace
import android.opengl.GLES20.glDepthFunc
import android.opengl.GLES20.glGetError
import android.opengl.GLES30
import android.os.ParcelFileDescriptor
import android.util.Log
import good.damn.apigl.GLApi
import good.damn.apigl.enums.GLEnumCullfaceModes
import good.damn.apigl.enums.GLEnumDefinitions
import good.damn.apigl.enums.GLEnumFrontFaceModes
import good.damn.apigl.models.GLMAttributes
import good.damn.common.COHandlerGl
import good.damn.common.COIRunnableBounds
import good.damn.common.matrices.COMatrix4x4
import good.damn.common.utils.COUtilsFile
import good.damn.engine.ASObject3d
import good.damn.wrapper.controllers.APControllerVr
import kotlin.random.Random

class APRendererNew(
    private val glHandler: COHandlerGl,
    private val glApi: GLApi,
    private val controller: APControllerVr
): COIRunnableBounds {


    override fun run(
        width: Int,
        height: Int
    ) {
        val attrs = GLMAttributes.Builder()
            .setPosition()
            .setTextureCoordinates()
            .setNormals()
            .build()

        val cullfaceSkySphere = glApi.createCullface(
            GLEnumCullfaceModes.BACK,
            GLEnumFrontFaceModes.CLOCK_WISE
        )

        val cullfaceMeshes = glApi.createCullface(
            GLEnumCullfaceModes.FRONT,
            GLEnumFrontFaceModes.CLOCK_WISE
        )

        val binderAttribute = glApi.createBinderAttribute(
            attrs
        )

        val program = glApi.createProgram(
            """
                #version 310 es
                uniform mat4 u_MVP;
                layout(location=0) in vec3 position;
                layout(location=1) in vec2 texCoord;
                layout(location=3) in vec3 normal;
                
                out vec2 textureCoord;
                
                void main() {
                    textureCoord = texCoord;
                    gl_Position = u_MVP * vec4(position, 1.0);
                }
                
            """.trimIndent(),
            """
                #version 310 es
                precision mediump float;
                
                uniform sampler2D uTexture;
                
                in vec2 textureCoord;
                out vec4 FragColor;
                void main() {
                    FragColor = vec4(texture(uTexture, textureCoord).rgb, 1.0);
                }
            """.trimIndent(),
            binderAttribute
        )

        glApi.releaseBinderAttribute(
            binderAttribute
        );

        val uniformLocation = glApi.getUniformLocation(
            program,
            "u_MVP"
        )

        val uniformTexture = glApi.getUniformLocation(
            program,
            "uTexture"
        )

        val vertexAttribute = glApi.createVertexAttribute(
            attrs
        )

        val textureSky = ParcelFileDescriptor.open(
            COUtilsFile.getPublicFile(
                "textures/sky/sky.jpg"
            ),
            ParcelFileDescriptor.MODE_READ_ONLY
        ).run {
            val texture = glApi.createTexture(
                fd
            )
            close()
            texture
        }

        val textureTerrain = ParcelFileDescriptor.open(
            COUtilsFile.getPublicFile(
                "textures/terrain/terrain.jpg"
            ),
            ParcelFileDescriptor.MODE_READ_ONLY
        ).run {
            val texture = glApi.createTexture(
                fd
            )
            close()
            texture
        }

        val matrixModelSky = COMatrix4x4()
        matrixModelSky.setRotationRadians(
            90f,
            0f,
            0f
        );
        matrixModelSky.setScale(
            50.0f,
            50.0f,
            50.0f
        )
        matrixModelSky.invalidateScaleRotation();
        matrixModelSky.invalidatePosition();

        val matrixModelTerrain = COMatrix4x4()
        matrixModelTerrain.setRotationRadians(
            0f,
            0f,
            0f
        );

        matrixModelTerrain.setPosition(
            0f,
            0f,
            2f
        )

        matrixModelTerrain.invalidatePosition();
        matrixModelTerrain.invalidateScaleRotation();

        val mvpMatrix = FloatArray(16)

        val descriptorVertexArraySky = ASObject3d.createFromFile(
            COUtilsFile.getPublicFile(
                "objs/sphere.fbx"
            )
        )?.get(0)?.run {
            val indices = rawIndices
                ?: return@run null

            val vertices = rawVertices
                ?: return@run null

            val desc = glApi.createVertexArray(
                vertexAttribute,
                vertices,
                indices
            )

            return@run desc
        }

        val descriptorVertexArrayTerrain = ASObject3d.createFromFile(
            COUtilsFile.getPublicFile(
                "objs/sphere.fbx"
            )
        )?.get(0)?.run {
            val indices = rawIndices
                ?: return@run null

            val vertices = rawVertices
                ?: return@run null

            val desc = glApi.createVertexArray(
                vertexAttribute,
                vertices,
                indices
            )

            glApi.releaseVertexAttribute(
                vertexAttribute
            );

            return@run desc
        }

        glHandler.registerCycleTask(
            object: COIRunnableBounds {
                override fun run(
                    width: Int,
                    height: Int
                ) {
                    glApi.useProgram(
                        program
                    )

                    controller.extractMVPMatrix(
                        mvpMatrix,
                        matrixModelSky
                    )

                    descriptorVertexArraySky?.apply {
                        glApi.setModelMatrix(
                            uniformLocation,
                            mvpMatrix
                        )

                        glApi.putTexture(
                            textureSky,
                            uniformTexture
                        )

                        glApi.setEnabled(
                            true,
                            GLEnumDefinitions.CULL_FACE
                        )

                        glApi.setCullface(
                            cullfaceSkySphere
                        )

                        glApi.drawMesh(
                            this,
                            GLES30.GL_TRIANGLES
                        )
                    }

                    controller.extractMVPMatrix(
                        mvpMatrix,
                        matrixModelTerrain
                    )

                    descriptorVertexArrayTerrain?.apply {
                        glApi.setModelMatrix(
                            uniformLocation,
                            mvpMatrix
                        )

                        glApi.putTexture(
                            textureTerrain,
                            uniformTexture
                        )

                        glApi.setEnabled(
                            true,
                            GLEnumDefinitions.CULL_FACE
                        )

                        glApi.setCullface(
                            cullfaceMeshes
                        )

                        glApi.drawMesh(
                            this,
                            GLES30.GL_TRIANGLES
                        )
                    }
                }

            }
        )
    }
}