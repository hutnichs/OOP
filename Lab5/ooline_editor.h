#ifndef OOLINEEDITOR_H
#define OOLINEEDITOR_H

#include "shape_editor.h"
#include "oolineshape.h"

class OOLineEditor : public ShapeEditor {
protected:
    SuperShape* CreateCurrentShape() override;
public:
    OOLineEditor();
};

#endif // OOLINEEDITOR_H
