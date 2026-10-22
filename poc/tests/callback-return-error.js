const window = new Gtk.Window();
window.connect('close-request', () => 'not a boolean');
NativeScript.emit(window, 'close-request');
window.destroy();
