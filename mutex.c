#include <sys/param.h>
#include <sys/module.h>
#include <sys/kernel.h>
#include <sys/systm.h>
#include <sys/conf.h>
#include <sys/uio.h>
#include <sys/malloc.h>

MALLOC_DECLARE(M_MUTEX);
MALLOC_DEFINE(M_MUTEX, "mutex", "Mutex test project");

static struct cdev *cdev;

static d_open_t     d_open;
static d_close_t    d_close;
static d_read_t     d_read;
static d_write_t    d_write;

static struct cdevsw mutex_cdevsw = {
    .d_version  = D_VERSION,
    .d_open     = d_open,
    .d_close    = d_close,
    .d_read     = d_read,
    .d_write    = d_write,
    .d_name     = "mutex"
};

static int d_open(struct cdev *dev, int oflags, int devtype, struct thread *td) {
    return (0);
}

static int d_close(struct cdev *dev, int fflag, int devtype, struct thread *td) {
    return (0);
}

static int d_read(struct cdev *dev, struct uio *uio, int ioflag) {
    static char ret = 'a';
    static int is_returning_eof = 1;
    int error;

    is_returning_eof = !is_returning_eof;

    if (is_returning_eof) {
        return (0);
    }

    error = uiomove(&ret, 1, uio);
    if (error != 0) {
        uprintf("Mutex driver error: uiomove failed\n");
        return (0);
    }

    ret++;


    return (0);
}

static int d_write(struct cdev *dev, struct uio *uio, int ioflag) {
    return (0);
}

static int d_modevent(module_t mod, int type, void *arg) {
    switch (type) {
    case MOD_LOAD:
        cdev = make_dev(&mutex_cdevsw, 0, UID_ROOT, GID_WHEEL, 0666, "mutex");
        uprintf("Mutex driver loaded\n");
        break;
    case MOD_UNLOAD:
        destroy_dev(cdev);
        uprintf("Mutex driver unloaded\n");
        break;
    default:
        return EOPNOTSUPP;
        break;
    }

    return 0;
}

DEV_MODULE(mutex, d_modevent, NULL);
