const window = new Gtk.Window();
window.title = 'NativeScript GNOME PoC';
window.defaultWidth = 420;
window.defaultHeight = 180;

const button = new Gtk.Button();
button.label = 'Click me';
window.child = button;
button.connect('clicked', () => {
    button.label = 'Clicked';
    print('NS_GNOME_DEMO_CLICKED');
});
window.present();
print('NS_GNOME_DEMO_READY');
