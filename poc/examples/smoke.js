function assert(value, message) {
    if (!value) throw new Error(message);
}
function rejects(action, message) {
    let rejected = false;
    try { action(); } catch (error) {
        rejected = typeof error.message === 'string' && error.message.length > 0;
    }
    assert(rejected, message);
}

assert(typeof NativeScript.engine === 'string', 'host identifies the actual engine');
assert(typeof NativeScript.importNamespace === 'undefined', 'no public namespace importer');
assert(GLib.strHasPrefix('NativeScript', 'Native'), 'namespace function and boolean return');
assert(GLib.asciiStrcasecmp('a', 'B') < 0, 'signed scalar return');
assert(typeof GLib.quarkFromString('ns-gnome-smoke') === 'number', 'unsigned scalar return');
assert(typeof Gio === 'object' && typeof Gio.SimpleAction === 'function', 'installed namespaces resolve without imports');

const window = new Gtk.Window();
const button = new Gtk.Button();
assert(window instanceof Gtk.Window, 'native constructor instanceof');
assert(button instanceof Gtk.Button && button instanceof Gtk.Widget, 'native prototype inheritance');
assert(button instanceof GObject.Object, 'GObject prototype inheritance');
assert(Object.prototype.hasOwnProperty.call(Gtk.Window.prototype, 'getChild'), 'methods live on class prototypes');
window.title = 'NativeScript Unicode 𝄞 Ελληνικά 日本語';
assert(window.title === 'NativeScript Unicode 𝄞 Ελληνικά 日本語', 'Unicode property round trip');
button.setLabel('Καλημέρα 世界');
assert(button.getLabel() === 'Καλημέρα 世界' && button.label === button.getLabel(), 'Unicode callable round trip');
window.child = button;
assert(window.child === button && window.getChild() === button, 'getter preserves native identity');
button.setSensitive(false);
assert(button.sensitive === false && button.getSensitive() === false, 'inherited methods and boolean conversion');
button.sensitive = true;
button.setSizeRequest(120, 50);
assert(button.widthRequest === 120, 'signed native arguments');
button.opacity = 0.5;
assert(Math.abs(button.opacity - 0.5) < 0.01, 'double native property conversion');
const adjustment = new Gtk.Adjustment(0, 0, 100, 1, 10, 0);
adjustment.upper = 100;
adjustment.setValue(37.5);
assert(adjustment.getValue() === 37.5, 'double callable round trip');
const constructed = Gtk.Button.newWithLabel('Metadata constructor');
assert(constructed instanceof Gtk.Button && constructed.label === 'Metadata constructor', 'GI static constructor');

let count = 0;
let handler;
handler = button.connect('clicked', native => {
    assert(native === button, 'signal GValue preserves identity');
    count += 1;
    button.label = 'Reentrant callback';
    button.disconnect(handler);
});
NativeScript.emit(button, 'clicked');
NativeScript.emit(button, 'clicked');
assert(count === 1 && button.getLabel() === 'Reentrant callback', 'native signal and reentrant disconnect');
button.disconnect(handler);
const close = window.connect('close-request', () => true);
assert(NativeScript.emit(window, 'close-request') === true, 'boolean native signal return');
window.disconnect(close);

rejects(() => button.setLabel(1), 'string kind guard');
rejects(() => button.setLabel('embedded\0NUL'), 'embedded NUL guard');
rejects(() => button.setLabel(), 'argument count guard');
rejects(() => button.setSensitive(1), 'boolean kind guard');
rejects(() => button.setSizeRequest(1.5, 1), 'integer fraction guard');
rejects(() => button.setSizeRequest(2147483648, 1), 'integer overflow guard');
rejects(() => button.setSizeRequest(NaN, 1), 'NaN guard');
rejects(() => button.setSizeRequest(Infinity, 1), 'infinity guard');
rejects(() => { button.widthRequest = -2; }, 'GParamSpec range guard');
rejects(() => { button.opacity = 2; }, 'double GParamSpec range guard');
rejects(() => { window.child = adjustment; }, 'property GType guard');
rejects(() => window.setChild(adjustment), 'callable GType guard');
rejects(() => Gtk.Window.prototype.setTitle.call(button, 'wrong receiver'), 'method receiver GType guard');
rejects(() => button.getAllocation(), 'unsupported out/struct signature');
rejects(() => GLib.strsplit('a,b', ',', 0), 'unsupported array return signature');
rejects(() => button.connect('notify', () => {}), 'unsupported signal signature');
rejects(() => NativeScript.emit(button, 'notify'), 'emit validates signature');
rejects(() => button.connect('does-not-exist', () => {}), 'unknown signal guard');
rejects(() => button.disconnect(0), 'invalid handler guard');
rejects(() => constructed.disconnect(handler), 'foreign handler guard');
rejects(() => new Gtk.Widget(), 'abstract constructor guard');
rejects(() => new Gtk.ApplicationWindow(), 'constructor arguments come from native metadata');
rejects(() => new Gtk.Button({label: 'unsupported bag'}), 'constructor argument guard');
rejects(() => { class Derived extends Gtk.Button {} new Derived(); }, 'native subclass registration is not implemented');

const inventory = NativeScript.inspectNamespace('Gtk');
assert(inventory.entries.some(entry => entry.supported && entry.kind === 'callable'), 'inventory exposes supported callables');
assert(inventory.entries.some(entry => !entry.supported && entry.reason.length > 0), 'inventory exposes explicit gaps');
window.child = null;
assert(window.child === null, 'nullable object property');
window.destroy();
print('NS_GNOME_SMOKE_OK');
