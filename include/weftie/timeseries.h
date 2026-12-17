#ifndef WEFTIE_TIMESERIES_H 
#define WEFTIE_TIMESERIES_H

#include <stddef.h>
#include <stdint.h>

/* Error Codes*/
#define WEFTIE_OK
#define WEFTIE_ERR_NULL    -1   /* unexpected NULL pointer  */
#define WEFTIE_ERR_OOM     -2   /* malloc failed            */
#define WEFTIE_ERR_EMPTY   -3   /* buffer empty             */
#define WEFTIE_ERR_RANGE   -4   /* timestamp out of range   */

/* Struct: single sample */
typedef struct {
    double timestamp;  /* Unix seconds format, es: 17194848000.0 */
    double value;      /* measured value */
} WeftieSample;

/* Opaque Type - hidden implementation */
typedef struct WeftieTS WeftieTS;

/* Life Cycle */
WeftieTS *weftie_ts_create(size_t capacity);
void      weftie_ts_destroy(WeftieTS *ts);
void      weftie_ts_reset  (WeftieTS *ts);

/* Writing */
int weftie_ts_push(WeftieTS *ts, double timestamp, double value);

/* Reading */
size_t weftie_ts_count (const WeftieTS *ts);
int    weftie_ts_latest(const WeftieTS *ts, WeftieSample *out);

/* Timewindow Querying */
int weftie_ts_query_range(const WeftieTS *ts,
                           double          t_start,
                           double          t_end,
                           WeftieSample   *out,
                           size_t         *out_count);

/* Aggregating */
int weftie_ts_max (const WeftieTS *ts, double t_start, double t_end, double *out);
int weftie_ts_min (const WeftieTS *ts, double t_start, double t_end, double *out);
int weftie_ts_mean(const WeftieTS *ts, double t_start, double t_end, double *out);

#endif /* WEFTIE_TIMESERIES_H */
