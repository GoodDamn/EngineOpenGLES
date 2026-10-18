package good.damn.common.matrices;

import android.opengl.Matrix;

import androidx.annotation.NonNull;

public final class COMatrix4x4 {

    static {
        System.loadLibrary(
            "common"
        );
    }

    private final long mPointer;

    public COMatrix4x4() {
        mPointer = createMatrix();
    }

    public final void multiplyMatrix(
        @NonNull final COMatrix4x4 matrixRight,
        @NonNull final COMatrix4x4 result
    ) {
        multiplyMatrix(
            mPointer,
            matrixRight.mPointer,
            result.mPointer
        );
    }

    public final void release() {
        releaseMatrix(mPointer);
    }

    public final long getPointer() {
        return getPointerToData(
            mPointer
        );
    }

    public final void setPosition(
        float x,
        float y,
        float z
    ) {
        setVector3(
            mPointer,
            x, y, z,
            (byte) 0
        );
    }

    public final void setRotationRadians(
        float x,
        float y,
        float z
    ) {
        setVector3(
            mPointer,
            x, y, z,
            (byte) 1
        );
    }

    public final void setScale(
        float x,
        float y,
        float z
    ) {
        setVector3(
            mPointer,
            x, y, z,
            (byte) 2
        );
    }

    public final void invalidateScaleRotation() {
        invalidatePosition(
            mPointer
        );
    }

    public final void invalidatePosition() {
        invalidateScaleRotation(
            mPointer
        );
    }

    private native void invalidateScaleRotation(
        long ptr
    );

    private native void invalidatePosition(
        long ptr
    );

    private native void setVector3(
        long ptr,
        float x,
        float y,
        float z,
        byte enumVector
    );

    private native long getPointerToData(
        long ptr
    );

    private native long createMatrix();

    private native void multiplyMatrix(
        long ptrMatrixLeft,
        long ptrMatrixRight,
        long ptrMatrixResult
    );

    private native void releaseMatrix(
        long ptr
    );
}
