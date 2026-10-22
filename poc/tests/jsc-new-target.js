function assert(value, message) {
    if (!value) throw new Error(message);
}
function rejectsSubclass(construct) {
    let caught;
    try { construct(); } catch (error) { caught = error; }
    assert(caught instanceof Error &&
        caught.message === 'Native subclass registration is not implemented',
        'native subclass must reach the backend with its actual new.target');
}

const button = new Gtk.Button();
assert(button instanceof Gtk.Button, 'ordinary native construction');
assert(Gtk.Button.name === 'Button', 'public constructor name');
assert(Gtk.Button.prototype.constructor === Gtk.Button, 'public prototype constructor');
class Derived extends Gtk.Button {}
rejectsSubclass(() => new Derived());
rejectsSubclass(() => Reflect.construct(Gtk.Button, [], Derived));
function Alternate() {}
Alternate.prototype = Gtk.Button.prototype;
rejectsSubclass(() => Reflect.construct(Gtk.Button, [], Alternate));
const direct = Reflect.construct(Gtk.Button, [], Gtk.Button);
assert(direct instanceof Gtk.Button, 'Reflect.construct with the registered target');
print('JSC_NEW_TARGET_OK');
