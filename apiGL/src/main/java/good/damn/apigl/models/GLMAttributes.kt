package good.damn.apigl.models

import java.util.LinkedList

class GLMAttributes private constructor(
    internal val attrsId: IntArray
) {
    class Builder {
        private val mAttrs = LinkedList<Int>()
        fun setPosition() = apply {
            mAttrs.add(0)
        }

        fun setTextureCoordinates() = apply {
            mAttrs.add(1)
        }

        fun setNormals() = apply {
            mAttrs.add(2)
        }

        fun build(): GLMAttributes {
            val attrIds = IntArray(
                mAttrs.size
            )

            mAttrs.forEachIndexed { index, it ->
                attrIds[index] = it
            }

            return GLMAttributes(
                attrIds
            )
        }
    }
}