#ifndef ENTIDAD_H
#define ENTIDAD_H
class entidad
{
    float posicion[2];
    float hitbox[2];
public:
    entidad();
    virtual void actualizar()=0;
    virtual bool colision(entidad* otra);
    virtual ~entidad();
    float getposicionx();
    float getposiciony();
    float gethitboxb();
    float gethitboxa();
    void setx(float x);
    void sety(float y);
    void setb(float b);
    void seta(float a);
};

#endif // ENTIDAD_H
