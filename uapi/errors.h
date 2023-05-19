#ifndef __UAPI_ERRORS_H__
#define __UAPI_ERRORS_H__

enum err_errors {
	ESUCCESS = 0,
	ECANCELED,
	EINVALID,
	ENOCAP,
	EOVERLAP,
	ENOSYS,
	EPERMIT,
	EGENERAL,
	ENOMEM,
	EAGAIN,

	ENOL1PT,
	ENOL2PT,
	ENOL3PT,
	ENOL4PT,

	/* for armv8-a  pagetable */
	ENOMAPPING,
};
enum err_errors2 {
	/* for fatfs */
	EIO = 5,
	ECOMM = 70,
	ETIMEDOUT = 110,
	EOPNOTSUPP = 95,
	EBADMSG = 74,
	ENOMEDIUM = 123,
	EINVAL = 22,
	EBUSY = 16,
	ENOENT = 2,
	ENOSPC = 28,
	/* for vfs */
	EEXIST = 40,
	EROFS = 30,
	EISDIR = 21,
	EBADF = 9,
	ENOTDIR = 20,
	EMUTEXLOCKED = 2010,
	EOCCUPIED,
};

#define ERR_TO_RETCODE(err) (uint64_t)(err)
#endif
