function assert(value, message) {
    if (!value) throw new Error(message);
}

assert(typeof Gtk === 'object', 'Gtk is a native global namespace');
assert(typeof Gtk.Window === 'function', 'Gtk.Window is a native constructor');
assert(typeof Gtk.Button === 'function', 'Gtk.Button is a native constructor');

const window = new Gtk.Window();
const button = new Gtk.Button();
assert(window instanceof Gtk.Window, 'window has its native class prototype');
assert(button instanceof Gtk.Button, 'button has its native class prototype');

window.title = 'NativeScript globals';
button.label = 'Hello GNOME';
window.child = button;
assert(window.title === 'NativeScript globals', 'native property reads match writes');
assert(button.label === 'Hello GNOME', 'native string properties work');
assert(window.child === button, 'native object properties preserve identity');
assert(window.getChild() === button, 'native methods use the same identity registry');

let clicked = false;
const handler = button.connect('clicked', () => {
    clicked = true;
    button.label = 'Callback reached JavaScript';
});
NativeScript.emit(button, 'clicked');
assert(clicked, 'a native signal reaches JavaScript');
assert(button.label === 'Callback reached JavaScript', 'callbacks can reenter native code');
button.disconnect(handler);
window.destroy();
print('NS_GNOME_NATIVE_SYNTAX_OK');
