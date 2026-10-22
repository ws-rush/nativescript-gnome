Adw.init();

const window = new Adw.Window();
window.title = 'NativeScript Libadwaita Demo';
window.defaultWidth = 560;
window.defaultHeight = 480;

const toolbar = new Adw.ToolbarView();
const header = new Adw.HeaderBar();
header.titleWidget = new Adw.WindowTitle('NativeScript', 'Libadwaita');
toolbar.addTopBar(header);

const page = new Adw.StatusPage();
page.iconName = 'system-run-symbolic';
page.title = 'Hello, GNOME';
page.description = 'A native libadwaita window powered by NativeScript.';

const button = new Gtk.Button();
button.label = 'Click me';
button.addCssClass('suggested-action');
button.addCssClass('pill');

const batteryButton = new Gtk.Button();
batteryButton.label = 'Check battery';
batteryButton.addCssClass('pill');

const batteryStatus = new Gtk.Label('Battery not checked yet.');
batteryStatus.wrap = true;
batteryStatus.addCssClass('dim-label');

const actions = new Gtk.Grid();
actions.columnSpacing = 12;
actions.rowSpacing = 12;
actions.columnHomogeneous = true;
actions.attach(button, 0, 0, 1, 1);
actions.attach(batteryButton, 1, 0, 1, 1);
actions.attach(batteryStatus, 0, 1, 2, 1);
page.child = actions;
toolbar.content = page;
window.content = toolbar;

let clicks = 0;
button.connect('clicked', () => {
    clicks++;
    page.description = `Button clicked ${clicks} time${clicks === 1 ? '' : 's'}.`;
    button.label = 'Click again';
    print('NS_GNOME_ADW_CLICKED');
});

let power = null;
batteryButton.connect('clicked', () => {
    try {
        if (!power) {
            const client = new UPowerGlib.Client();
            power = { client, device: client.getDisplayDevice() };
        }
        const { client, device } = power;
        if (!device || !device.isPresent) {
            batteryStatus.label = 'No system battery detected.';
        } else {
            const percentage = device.percentage;
            if (!Number.isFinite(percentage) || percentage < 0 || percentage > 100) {
                throw new Error('Invalid battery percentage');
            }
            batteryStatus.label = `Battery: ${Math.round(percentage)}% · ${client.onBattery ? 'On battery power' : 'Plugged in'}`;
        }
    } catch (err) {
        batteryStatus.label = 'Battery information unavailable.';
        print(`Battery check failed: ${err.message}`);
    }
    print('NS_GNOME_ADW_BATTERY_CHECKED');
});

window.present();
print('NS_GNOME_ADW_READY');
