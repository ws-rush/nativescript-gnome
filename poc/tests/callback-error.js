const button = new Gtk.Button();
button.connect('clicked', () => {
    throw new Error('NS_GNOME_EXPECTED_CALLBACK_FAILURE');
});
NativeScript.emit(button, 'clicked');
