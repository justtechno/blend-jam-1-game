#include <gameplay/gameplay_objects.h>
#include <raylib.h>
#include <raymath.h>

BoundingBox get_object_hitbox(object obj) {
	BoundingBox b = GetModelBoundingBox(obj.model);
	b.min = Vector3Add(b.min, obj.pos);
	b.max = Vector3Add(b.max, obj.pos);
	return b;
}

void draw_object(object obj) {
	DrawModel(obj.model, obj.pos, 1.0f, obj.col);
}

object init_object(Model m, Vector3 pos, Color tint) {
	object o;
	o.col = tint; o.pos = pos; o.model = m;
	return o;
}
