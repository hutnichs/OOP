#include "cubeShape.h"
#include <math.h>

void CubeShape::Show(QPainter *painter) {

    long origX1 = xs1, origY1 = ys1, origX2 = xs2, origY2 = ys2;

    long grDiag = sqrt((origX2-origX1)*(origX2-origX1)+
                       (origY1-origY2)*(origY1-origY2));
    long grDgPr = grDiag/sqrt(2);
    long rebro = 2*grDiag/(1+2*sqrt(2));
    long rbrPr = rebro/(2*sqrt(2));

    if(xs2 > xs1) {
        Shape::Set(origX1+grDgPr-rebro, origY1-grDgPr+rebro,
                   origX1+grDgPr, origY1-grDgPr);
        RectangleShape::Show(painter);

        Shape::Set(origX1, origY1, origX1+rbrPr, origY1-rbrPr);
        LineShape::Show(painter);

        Shape::Set(origX1, origY1, origX1+rebro, origY1-rebro);
        RectangleShape::Show(painter);

        Shape::Set(origX1, origY1-rebro, origX1+rbrPr, origY1-rebro-rbrPr);
        LineShape::Show(painter);

        Shape::Set(origX1+rebro, origY1-rebro, origX1+rebro+rbrPr, origY1-rebro-rbrPr);
        LineShape::Show(painter);

        Shape::Set(origX1+rebro, origY1, origX1+rebro+rbrPr, origY1-rbrPr);
        LineShape::Show(painter);
    }
    else {
        Shape::Set(origX2+grDgPr-rebro, origY2-grDgPr+rebro,
                   origX2+grDgPr, origY2-grDgPr);
        RectangleShape::Show(painter);

        Shape::Set(origX2, origY2, origX2+rbrPr, origY2-rbrPr);
        LineShape::Show(painter);

        Shape::Set(origX2, origY2, origX2+rebro, origY2-rebro);
        RectangleShape::Show(painter);

        Shape::Set(origX2, origY2-rebro, origX2+rbrPr, origY2-rebro-rbrPr);
        LineShape::Show(painter);

        Shape::Set(origX2+rebro, origY2-rebro, origX2+rebro+rbrPr, origY2-rebro-rbrPr);
        LineShape::Show(painter);

        Shape::Set(origX2+rebro, origY2, origX2+rebro+rbrPr, origY2-rbrPr);
        LineShape::Show(painter);
    }
    Shape::Set(origX1, origY1, origX2, origY2);
}

QString CubeShape::GetName() const
{
    return "Куб";
}
