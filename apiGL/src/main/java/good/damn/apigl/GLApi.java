package good.damn.apigl;

import androidx.annotation.NonNull;

import good.damn.apigl.enums.GLEnumCullfaceModes;
import good.damn.apigl.enums.GLEnumDefinitions;
import good.damn.apigl.enums.GLEnumFrontFaceModes;
import good.damn.apigl.models.GLMAttributes;

public final class GLApi {

    static {
        System.loadLibrary(
            "apiGL"
        );
    }

    private final long mApiRef;

    public GLApi() {
        mApiRef = create();
    }

    private native long create();

    public final int createProgram(
        @NonNull final String srcVertex,
        @NonNull final String srcFragment,
        final long binderAttribute
    ) {
        return createProgram(
            mApiRef,
            srcVertex,
            srcFragment,
            binderAttribute
        );
    }

    public final void drawMesh(
        long vertexArray,
        int mode
    ) {
        drawMesh(
            mApiRef,
            vertexArray,
            mode
        );
    }

    public final void setModelMatrix(
        int uniformLocation,
        float[] model
    ) {
        setModelMatrix(
            mApiRef,
            uniformLocation,
            model
        );
    }

    public final long createVertexAttribute(
        @NonNull final GLMAttributes attrs
    ) {
        return createVertexAttribute(
            mApiRef,
            attrs.getAttrsId$apiGL_debug()
        );
    }


    public final long createBinderAttribute(
        @NonNull final GLMAttributes attrs
        ) {
        return createBinderAttribute(
            mApiRef,
            attrs.getAttrsId$apiGL_debug()
        );
    }

    public final long createCullface(
        @NonNull final GLEnumCullfaceModes mode,
        @NonNull final GLEnumFrontFaceModes frontFace
    ) {
        return nCreateCullface(
            mApiRef,
            mode.getId$apiGL_debug(),
            frontFace.getId$apiGL_debug()
        );
    }

    public final void setCullface(
        long reference
    ) {
        nSetCullface(
            mApiRef,
            reference
        );
    }

    public final void useProgram(
        final int program
    ) {
        useProgram(
            mApiRef,
            program
        );
    }

    public final int getUniformLocation(
        final int program,
        @NonNull final String name
    ) {
        return getUniformLocation(
            mApiRef,
            program,
            name
        );
    }

    public final long createVertexArray(
        final long vertexAttribute,
        @NonNull final float[] vertices,
        @NonNull final int[] indices
    ) {
        return createVertexArray(
            mApiRef,
            vertexAttribute,
            vertices,
            indices
        );
    }

    public final long createTexture(
        final int fileDescriptor
    ) {
        return createTexture(
            mApiRef,
            fileDescriptor
        );
    }

    public final void putTexture(
        long texture,
        int uniformTexture
    ) {
        putTexture(
            mApiRef,
            texture,
            uniformTexture
        );
    }

    public final void setEnabled(
        boolean isEnabled,
        @NonNull final GLEnumDefinitions what
        ) {
        setEnabled(
            mApiRef,
            what.getId$apiGL_debug(),
            isEnabled
        );
    }







    private native int createProgram(
        long api,
        @NonNull final String srcVertex,
        @NonNull final String srcFragment,
        long binderAttribute
    );

    private native void drawMesh(
        long api,
        long vertexArray,
        int mode
    );


    private native void setModelMatrix(
        long api,
        int uniformLocation,
        float[] model
    );


    private native long createVertexAttribute(
        long api,
        int[] attrs
    );

    private native long createBinderAttribute(
        long api,
        int[] attrs
    );

    private native void setEnabled(
        long api,
        short what,
        boolean isEnabled
    );

    private native void useProgram(
        long api,
        int program
    );

    private native int getUniformLocation(
        long api,
        int program,
        @NonNull final String name
    );

    private native long createVertexArray(
        long api,
        long vertexAttribute,
        float[] vertices,
        int[] indices
    );

    private native void nSetCullface(
        long api,
        long reference
    );

    private native long nCreateCullface(
        long api,
        byte mode,
        byte fronFace
    );

    private native long createTexture(
        long api,
        int fileDescriptor
    );

    private native void putTexture(
        long api,
        long texture,
        int uniformTexture
    );

    public native void releaseCullface(
        long reference
    );

    public native void releaseBinderAttribute(
        long reference
    );

    public native void releaseVertexAttribute(
        long reference
    );
}
