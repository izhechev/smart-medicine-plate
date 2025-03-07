import React from 'react';
import {
  Chart as ChartJS,
  CategoryScale,
  LinearScale,
  PointElement,
  LineElement,
  Title,
  Tooltip,
  Legend,
  TimeScale
} from 'chart.js';
import { Line } from 'react-chartjs-2';
import zoomPlugin from 'chartjs-plugin-zoom';
import 'chartjs-adapter-moment';
import { Button, Card, Text } from '@mantine/core';
import { IconRefresh } from '@tabler/icons';

const testData = [{
    "x": "2022-01-05T08:35:05Z",
    "y": 16
  }, {
    "x": "2022-02-09T14:54:30Z",
    "y": 24
  }, {
    "x": "2022-05-24T13:53:05Z",
    "y": 16
  }, {
    "x": "2022-11-01T19:51:15Z",
    "y": 19
  }, {
    "x": "2022-09-22T06:09:29Z",
    "y": 18
  }, {
    "x": "2022-04-13T07:08:24Z",
    "y": 16
  }, {
    "x": "2022-03-15T01:43:03Z",
    "y": 18
  }, {
    "x": "2021-11-19T09:49:11Z",
    "y": 24
  }, {
    "x": "2022-04-14T14:43:33Z",
    "y": 17
  }, {
    "x": "2022-08-19T14:47:31Z",
    "y": 22
  }, {
    "x": "2022-02-12T23:02:37Z",
    "y": 24
  }, {
    "x": "2022-05-02T13:03:06Z",
    "y": 24
  }, {
    "x": "2021-12-08T04:16:38Z",
    "y": 25
  }, {
    "x": "2022-10-30T13:21:26Z",
    "y": 24
  }, {
    "x": "2022-02-01T22:22:19Z",
    "y": 20
  }, {
    "x": "2021-12-21T04:55:37Z",
    "y": 22
  }, {
    "x": "2022-05-02T20:15:06Z",
    "y": 15
  }, {
    "x": "2022-02-06T01:29:24Z",
    "y": 15
  }, {
    "x": "2021-12-09T13:22:21Z",
    "y": 19
  }, {
    "x": "2022-09-17T04:28:46Z",
    "y": 18
  }, {
    "x": "2022-03-19T10:03:18Z",
    "y": 20
  }, {
    "x": "2022-09-16T12:49:50Z",
    "y": 15
  }, {
    "x": "2022-05-21T03:23:42Z",
    "y": 17
  }, {
    "x": "2022-02-21T09:26:18Z",
    "y": 17
  }, {
    "x": "2022-10-24T02:21:14Z",
    "y": 23
  }, {
    "x": "2021-11-12T14:37:41Z",
    "y": 21
  }, {
    "x": "2022-03-24T04:37:31Z",
    "y": 25
  }, {
    "x": "2021-11-01T07:02:23Z",
    "y": 18
  }, {
    "x": "2022-02-08T05:05:07Z",
    "y": 20
  }, {
    "x": "2021-12-23T16:41:53Z",
    "y": 22
  }, {
    "x": "2022-04-09T12:47:28Z",
    "y": 16
  }, {
    "x": "2022-03-28T23:37:19Z",
    "y": 21
  }, {
    "x": "2022-05-16T16:45:08Z",
    "y": 17
  }, {
    "x": "2022-10-20T09:08:44Z",
    "y": 22
  }, {
    "x": "2022-04-13T19:56:12Z",
    "y": 20
  }, {
    "x": "2022-04-18T18:54:04Z",
    "y": 25
  }, {
    "x": "2022-09-05T07:28:24Z",
    "y": 18
  }, {
    "x": "2022-08-04T06:06:15Z",
    "y": 24
  }, {
    "x": "2022-07-05T15:31:54Z",
    "y": 24
  }, {
    "x": "2022-05-28T19:53:15Z",
    "y": 15
  }, {
    "x": "2021-12-09T19:08:07Z",
    "y": 15
  }, {
    "x": "2021-11-20T04:41:29Z",
    "y": 19
  }, {
    "x": "2021-12-12T03:58:40Z",
    "y": 15
  }, {
    "x": "2022-03-11T01:10:19Z",
    "y": 15
  }, {
    "x": "2022-01-11T03:59:56Z",
    "y": 21
  }, {
    "x": "2022-09-08T12:25:42Z",
    "y": 23
  }, {
    "x": "2022-03-29T08:05:00Z",
    "y": 19
  }, {
    "x": "2022-03-17T10:36:34Z",
    "y": 16
  }, {
    "x": "2021-12-21T18:28:33Z",
    "y": 23
  }, {
    "x": "2022-10-13T21:37:08Z",
    "y": 15
  }, {
    "x": "2022-07-25T17:50:53Z",
    "y": 23
  }, {
    "x": "2022-02-09T01:30:42Z",
    "y": 17
  }, {
    "x": "2022-08-08T16:23:36Z",
    "y": 22
  }, {
    "x": "2022-04-14T05:06:07Z",
    "y": 25
  }, {
    "x": "2022-11-07T04:19:58Z",
    "y": 21
  }, {
    "x": "2021-12-24T16:44:32Z",
    "y": 23
  }, {
    "x": "2022-10-01T12:04:42Z",
    "y": 23
  }, {
    "x": "2022-04-05T00:49:05Z",
    "y": 18
  }, {
    "x": "2022-05-21T06:48:54Z",
    "y": 23
  }, {
    "x": "2022-03-02T19:24:33Z",
    "y": 16
  }, {
    "x": "2022-08-25T11:27:04Z",
    "y": 18
  }, {
    "x": "2022-11-07T21:34:08Z",
    "y": 20
  }, {
    "x": "2022-07-13T05:21:02Z",
    "y": 17
  }, {
    "x": "2022-10-09T17:13:44Z",
    "y": 15
  }, {
    "x": "2022-09-06T01:36:13Z",
    "y": 23
  }, {
    "x": "2022-09-07T21:53:28Z",
    "y": 24
  }, {
    "x": "2022-06-29T17:18:00Z",
    "y": 23
  }, {
    "x": "2022-10-07T06:07:54Z",
    "y": 19
  }, {
    "x": "2022-03-21T13:50:41Z",
    "y": 23
  }, {
    "x": "2022-01-24T04:30:09Z",
    "y": 16
  }, {
    "x": "2022-01-12T00:07:12Z",
    "y": 23
  }, {
    "x": "2022-01-27T16:02:20Z",
    "y": 17
  }, {
    "x": "2022-08-10T16:41:04Z",
    "y": 25
  }, {
    "x": "2022-01-07T08:36:02Z",
    "y": 20
  }, {
    "x": "2022-07-23T10:20:04Z",
    "y": 20
  }, {
    "x": "2021-11-04T05:06:22Z",
    "y": 18
  }, {
    "x": "2022-03-27T02:09:15Z",
    "y": 20
  }, {
    "x": "2022-03-03T11:46:00Z",
    "y": 18
  }, {
    "x": "2022-03-03T23:15:49Z",
    "y": 24
  }, {
    "x": "2022-02-15T01:56:40Z",
    "y": 19
  }, {
    "x": "2022-11-06T02:08:22Z",
    "y": 21
  }, {
    "x": "2022-04-11T21:51:23Z",
    "y": 21
  }, {
    "x": "2022-05-23T10:21:31Z",
    "y": 16
  }, {
    "x": "2022-02-18T02:05:57Z",
    "y": 17
  }, {
    "x": "2021-11-24T06:40:04Z",
    "y": 24
  }, {
    "x": "2022-07-23T08:07:38Z",
    "y": 17
  }, {
    "x": "2022-09-24T15:51:58Z",
    "y": 18
  }, {
    "x": "2022-06-17T10:16:10Z",
    "y": 19
  }, {
    "x": "2022-04-24T22:52:11Z",
    "y": 15
  }, {
    "x": "2022-04-01T02:00:42Z",
    "y": 19
  }, {
    "x": "2022-08-25T13:02:41Z",
    "y": 22
  }, {
    "x": "2022-03-07T15:29:24Z",
    "y": 16
  }, {
    "x": "2022-01-07T20:07:06Z",
    "y": 15
  }, {
    "x": "2022-11-04T01:24:54Z",
    "y": 22
  }, {
    "x": "2022-02-19T19:59:21Z",
    "y": 25
  }, {
    "x": "2022-04-20T11:47:42Z",
    "y": 19
  }, {
    "x": "2022-08-13T23:42:30Z",
    "y": 23
  }, {
    "x": "2022-07-18T08:47:45Z",
    "y": 19
  }, {
    "x": "2022-02-27T10:26:02Z",
    "y": 24
  }, {
    "x": "2021-11-26T23:46:20Z",
    "y": 16
  }];

  testData.sort(function(a,b){
    return new Date(b.x) - new Date(a.x);
  });

  let testData2 = testData.map((p) => {
    return {"x": p.x, "y": p.y - 6}
  });

  let averageLine = testData.map((p, i) => {
    let x1 = p.x;
    let x2 = testData2[i].x;
    let xAvg = (x1+x2)/2;

    let y1 = p.y;
    let y2 = testData2[i].y;
    let yAvg = (y1+y2)/2;
    return {"x": xAvg, "y": yAvg};
  });


ChartJS.register(
    zoomPlugin,
  CategoryScale,
  LinearScale,
  PointElement,
  LineElement,
  Title,
  Tooltip,
  Legend,
  TimeScale
);

export const options = {
    type: 'line',
    scales: {
        x: {  
            type: 'time',
            title: {
              display: true,
              text: 'Timestamp'
            },
            time: {
                min: new Date(testData[0].x).getTime(),
                max: new Date(testData[testData.length - 1].x).getTime(),
                tooltipFormat: "YYYY-MM-DD HH:mm",
                displayFormats: {
                    millisecond: "HH:mm:ss.SSS",
                    second: "HH:mm:ss",
                    minute: "dd HH:mm",
                    hour: "dd HH:mm",
                  },
            }
          },
        y: {
          title: {
            display: true,
            text: 'UV Light (mW/m2)'
          }
        }
      },     
  responsive: true,
  plugins: {
    legend: {
      position: 'top',
    },
    title: {
      display: true,
      text: 'UV Light chart',
    },
    zoom: {
        zoom: {
          wheel: {
            enabled: true // SET SCROOL ZOOM TO TRUE
          },
          mode: "x",
          speed: 0.1
        },
        pan: {
          enabled: true,
          mode: "x",
        },
        limits: {
          // x: {min: new Date(testData[0].x), max: new Date(testData[testData.length - 1].x)}
          x: {min: 'original', y: 'original'}
        }
      },
  },
  interaction : {
    axis: 'xy',
    mode: 'nearest',
    intersect: false
  },
};

export const data = {
    labels: testData.map(row => row.x),
  datasets: [
    {
      label: 'Light front',
      data: testData.map(row => row.y),
      borderColor: '#FE8787',
      backgroundColor: '#FFB3B3',
      hidden: true
    },
    {
      label: 'Light back',
      data: testData2.map(row => row.y),
      borderColor: '#FFB84E',
      backgroundColor: '#FFDBA4',
      hidden: true
    },
    {
      label: 'Light average',
      data: averageLine.map(row => row.y),
      borderColor: '#87b870',
      backgroundColor: '#b6e2a1',
    }
  ],
};

export function LighChart(props) {
    const chartRef = React.useRef(null);

    const handleResetZoom = () => {
      if (chartRef && chartRef.current) {
        chartRef.current.resetZoom();
      }
    };

  return (
    <div>
    <Card withBorder radius='md' shadow='md'>
        <div style={{width: 540}}>
            <Line ref={chartRef} options={options} data={data} />      
        </div>
        <div style={{display: 'flex', gap: '0.6em'}}>
          <Button leftIcon={<IconRefresh />} onClick={handleResetZoom}>Reset zoom</Button>
          {props.error ? <Text color='red'>An error was detected with this sensor. Please check it.</Text> : null}
        </div>
      </Card>
    </div>
  );
}
