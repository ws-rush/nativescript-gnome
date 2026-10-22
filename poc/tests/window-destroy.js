const window = new Gtk.Window();
window.destroy();

for (const operation of [
    () => window.present(),
    () => window.title,
    () => { window.title = 'Destroyed'; },
    () => window.destroy(),
]) {
    let rejected = false;
    try {
        operation();
    } catch (error) {
        rejected = error.message === 'Native window has been destroyed';
    }
    if (!rejected) throw new Error('Destroyed native windows must reject further access');
}
print('NS_GNOME_WINDOW_DESTROY_OK');
