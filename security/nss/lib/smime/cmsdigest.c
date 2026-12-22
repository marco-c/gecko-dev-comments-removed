







#include "cmslocal.h"

#include "cert.h"
#include "keyhi.h"
#include "secitem.h"
#include "secoid.h"
#include "pk11func.h"
#include "prtime.h"
#include "secerr.h"
#include "smime.h"

#include <limits.h>


#ifdef CMS_FIND_LEAK_MULTIPLE
static int stop_on_err = 1;
static int global_num_digests = 0;
#endif

struct digestPairStr {
    const SECHashObject *digobj;
    void *digcx;
};
typedef struct digestPairStr digestPair;

struct NSSCMSDigestContextStr {
    PRBool saw_contents;
    PLArenaPool *pool;
    int digcnt;
    
    HASH_HashType *hashTypes;
    
    digestPair digPairs[HASH_AlgTOTAL];
};





NSSCMSDigestContext *
NSS_CMSDigestContext_StartMultiple(SECAlgorithmID **digestalgs)
{
    PLArenaPool *pool;
    NSSCMSDigestContext *cmsdigcx;
    int digcnt;
    int i;

#ifdef CMS_FIND_LEAK_MULTIPLE
    PORT_Assert(global_num_digests == 0 || !stop_on_err);
#endif

    digcnt = (digestalgs == NULL) ? 0 : NSS_CMSArray_Count((void **)digestalgs);
    


    
    if (digcnt < 0 || digcnt > INT_MAX - 1 ||
        (size_t)digcnt > SIZE_MAX / sizeof(digestPair)) {
        PORT_SetError(SEC_ERROR_INVALID_ARGS);
        return NULL;
    }
    pool = PORT_NewArena(2048);
    if (!pool)
        return NULL;

    cmsdigcx = PORT_ArenaZNew(pool, NSSCMSDigestContext);
    if (cmsdigcx == NULL)
        goto loser;

    cmsdigcx->saw_contents = PR_FALSE;
    cmsdigcx->pool = pool;
    cmsdigcx->digcnt = digcnt;

    cmsdigcx->hashTypes = PORT_ArenaZNewArray(pool, HASH_HashType, digcnt);
    if (cmsdigcx->hashTypes == NULL) {
        goto loser;
    }

    


    for (i = 0; i < digcnt; i++) {
        const SECHashObject *digobj;
        digestPair *pair;
        void *digcx;

        if (!NSS_SMIMEUtil_SigningAllowed(digestalgs[i])) {
            goto loser;
        }
        digobj = NSS_CMSUtil_GetHashObjByAlgID(digestalgs[i]);
        







        if (digobj == NULL)
            continue;

        pair = &cmsdigcx->digPairs[digobj->type];
        if (pair->digcx == NULL) {
            digcx = (*digobj->create)();
            if (digcx == NULL)
                continue;
            (*digobj->begin)(digcx);
            pair->digobj = digobj;
            pair->digcx = digcx;
#ifdef CMS_FIND_LEAK_MULTIPLE
            global_num_digests++;
#endif
        }
        cmsdigcx->hashTypes[i] = digobj->type;
    }
    return cmsdigcx;

loser:
    
    for (i = 0; cmsdigcx && i < HASH_AlgTOTAL; i++) {
        digestPair *pair = &cmsdigcx->digPairs[i];
        if (pair->digcx) {
            (*pair->digobj->destroy)(pair->digcx, PR_TRUE);
#ifdef CMS_FIND_LEAK_MULTIPLE
            --global_num_digests;
#endif
        }
    }
    if (pool) {
        PORT_FreeArena(pool, PR_FALSE);
    }
    return NULL;
}





NSSCMSDigestContext *
NSS_CMSDigestContext_StartSingle(SECAlgorithmID *digestalg)
{
    SECAlgorithmID *digestalgs[] = { NULL, NULL }; 

    digestalgs[0] = digestalg;
    return NSS_CMSDigestContext_StartMultiple(digestalgs);
}




void
NSS_CMSDigestContext_Update(NSSCMSDigestContext *cmsdigcx,
                            const unsigned char *data, int len)
{
    int i;
    digestPair *pair = cmsdigcx->digPairs;

    cmsdigcx->saw_contents = PR_TRUE;

    for (i = 0; i < HASH_AlgTOTAL; i++, pair++) {
        if (pair->digcx) {
            (*pair->digobj->update)(pair->digcx, data, len);
        }
    }
}




void
NSS_CMSDigestContext_Cancel(NSSCMSDigestContext *cmsdigcx)
{
    int i;
    digestPair *pair = cmsdigcx->digPairs;

    for (i = 0; i < HASH_AlgTOTAL; i++, pair++) {
        if (pair->digcx) {
            (*pair->digobj->destroy)(pair->digcx, PR_TRUE);
#ifdef CMS_FIND_LEAK_MULTIPLE
            --global_num_digests;
#endif
        }
    }
#ifdef CMS_FIND_LEAK_MULTIPLE
    PORT_Assert(global_num_digests == 0 || !stop_on_err);
#endif
    PORT_FreeArena(cmsdigcx->pool, PR_FALSE);
}





SECStatus
NSS_CMSDigestContext_FinishMultiple(NSSCMSDigestContext *cmsdigcx,
                                    PLArenaPool *poolp,
                                    SECItem ***digestsp)
{
    SECItem **digests = NULL;
    unsigned char hashes[HASH_AlgTOTAL][HASH_LENGTH_MAX];
    unsigned int hashLengths[HASH_AlgTOTAL] = { 0 };
    digestPair *pair;
    void *mark;
    int i;
    SECStatus rv = SECSuccess;

    
    if (digestsp == NULL || !cmsdigcx->saw_contents) {
        goto cleanup;
    }

    mark = PORT_ArenaMark(poolp);

    
    digests = PORT_ArenaNewArray(poolp, SECItem *, cmsdigcx->digcnt + 1);
    if (!digests) {
        PORT_ArenaRelease(poolp, mark);
        rv = SECFailure;
        goto cleanup;
    }

    for (i = 0; i < cmsdigcx->digcnt; i++) {
        HASH_HashType type = cmsdigcx->hashTypes[i];
        SECItem digest;

        if (type == HASH_AlgNULL) {
            digests[i] = NULL;
            continue;
        }

        
        if (hashLengths[type] == 0) {
            pair = &cmsdigcx->digPairs[type];
            hashLengths[type] = pair->digobj->length;
            (*pair->digobj->end)(pair->digcx, hashes[type], &hashLengths[type],
                                 hashLengths[type]);
        }

        digest.type = siBuffer;
        digest.data = hashes[type];
        digest.len = hashLengths[type];
        digests[i] = SECITEM_ArenaDupItem(poolp, &digest);
        if (!digests[i]) {
            rv = SECFailure;
            break;
        }
    }
    if (rv == SECSuccess) {
        digests[i] = NULL;
        PORT_ArenaUnmark(poolp, mark);
    } else {
        PORT_ArenaRelease(poolp, mark);
    }

cleanup:
    NSS_CMSDigestContext_Cancel(cmsdigcx);
    


    if (rv == SECSuccess && digestsp && digests) {
        *digestsp = digests;
    }
    return rv;
}





SECStatus
NSS_CMSDigestContext_FinishSingle(NSSCMSDigestContext *cmsdigcx,
                                  PLArenaPool *poolp,
                                  SECItem *digest)
{
    SECStatus rv = SECFailure;
    SECItem **dp = NULL;
    PLArenaPool *arena = NULL;

    if ((arena = PORT_NewArena(1024)) == NULL)
        goto loser;

    
    rv = NSS_CMSDigestContext_FinishMultiple(cmsdigcx, arena, &dp);
    if (rv == SECSuccess && dp && dp[0]) {
        
        rv = SECITEM_CopyItem(poolp, digest, dp[0]);
    }
loser:
    if (arena)
        PORT_FreeArena(arena, PR_FALSE);

    return rv;
}
