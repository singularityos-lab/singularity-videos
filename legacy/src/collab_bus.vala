namespace Singularity.Apps.Videos {

    [DBus (name = "dev.sinty.Collab.Video1")]
    public class VideoCollabBus : GLib.Object {
        private unowned VideosApp app;

        public VideoCollabBus (VideosApp app) {
            this.app = app;
        }

        public void receive (string title, string payload, string from) throws GLib.Error {
            string uri = payload.strip ();
            if (!Singularity.Collab.PlayTogether.is_remote_uri (uri)) throw new GLib.IOError.INVALID_DATA ("not a video address");
            app.ensure_window ().open_uri (uri);
        }

        public void join (string session, string title, string snapshot, string role, string from) throws GLib.Error {
            app.join_together (session, title, snapshot, role, from);
        }
    }
}
