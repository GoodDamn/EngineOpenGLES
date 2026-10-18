package good.damn.common.matrices;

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

    public final long getPointer() {
        return mPointer;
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
