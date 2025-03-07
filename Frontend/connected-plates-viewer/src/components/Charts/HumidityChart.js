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
  "x": "2022-10-10T19:40:49Z",
  "y": 72
}, {
  "x": "2022-01-04T02:11:21Z",
  "y": 52
}, {
  "x": "2022-10-23T11:12:35Z",
  "y": 80
}, {
  "x": "2022-02-03T02:31:07Z",
  "y": 61
}, {
  "x": "2022-07-03T10:24:21Z",
  "y": 63
}, {
  "x": "2021-12-01T08:25:27Z",
  "y": 61
}, {
  "x": "2022-01-10T20:23:15Z",
  "y": 52
}, {
  "x": "2022-06-08T19:35:06Z",
  "y": 69
}, {
  "x": "2021-12-01T20:59:14Z",
  "y": 68
}, {
  "x": "2022-01-10T06:45:28Z",
  "y": 76
}, {
  "x": "2022-10-14T10:12:06Z",
  "y": 74
}, {
  "x": "2022-09-26T15:03:20Z",
  "y": 60
}, {
  "x": "2022-02-02T15:16:28Z",
  "y": 63
}, {
  "x": "2022-10-24T02:45:32Z",
  "y": 59
}, {
  "x": "2022-04-07T20:23:54Z",
  "y": 61
}, {
  "x": "2021-12-19T22:58:41Z",
  "y": 52
}, {
  "x": "2021-12-01T04:07:53Z",
  "y": 71
}, {
  "x": "2021-11-08T14:29:05Z",
  "y": 61
}, {
  "x": "2022-09-15T23:56:07Z",
  "y": 66
}, {
  "x": "2022-10-10T05:12:21Z",
  "y": 57
}, {
  "x": "2021-11-02T05:56:41Z",
  "y": 56
}, {
  "x": "2022-10-20T13:02:49Z",
  "y": 57
}, {
  "x": "2022-09-07T15:50:33Z",
  "y": 76
}, {
  "x": "2022-04-02T10:20:59Z",
  "y": 77
}, {
  "x": "2022-02-01T17:11:35Z",
  "y": 51
}, {
  "x": "2022-02-27T02:46:07Z",
  "y": 61
}, {
  "x": "2022-11-06T05:20:32Z",
  "y": 71
}, {
  "x": "2022-10-13T23:55:49Z",
  "y": 77
}, {
  "x": "2022-06-05T13:46:21Z",
  "y": 63
}, {
  "x": "2022-02-17T14:23:08Z",
  "y": 54
}, {
  "x": "2022-02-11T05:07:23Z",
  "y": 63
}, {
  "x": "2022-06-30T13:25:54Z",
  "y": 50
}, {
  "x": "2022-08-17T07:01:09Z",
  "y": 68
}, {
  "x": "2022-10-09T06:17:51Z",
  "y": 61
}, {
  "x": "2022-07-28T08:53:22Z",
  "y": 71
}, {
  "x": "2022-03-03T08:15:59Z",
  "y": 62
}, {
  "x": "2022-10-09T03:59:54Z",
  "y": 71
}, {
  "x": "2022-11-04T00:47:53Z",
  "y": 73
}, {
  "x": "2022-02-05T22:00:05Z",
  "y": 80
}, {
  "x": "2022-01-03T07:14:47Z",
  "y": 57
}, {
  "x": "2022-10-20T23:35:59Z",
  "y": 77
}, {
  "x": "2021-11-20T18:26:43Z",
  "y": 67
}, {
  "x": "2022-10-05T23:23:14Z",
  "y": 76
}, {
  "x": "2022-10-22T20:17:00Z",
  "y": 67
}, {
  "x": "2021-12-17T23:01:40Z",
  "y": 65
}, {
  "x": "2021-12-06T10:34:38Z",
  "y": 78
}, {
  "x": "2022-05-09T21:20:02Z",
  "y": 50
}, {
  "x": "2022-01-12T16:17:39Z",
  "y": 66
}, {
  "x": "2022-10-02T05:48:17Z",
  "y": 55
}, {
  "x": "2022-04-21T00:19:32Z",
  "y": 69
}, {
  "x": "2022-10-05T06:34:20Z",
  "y": 60
}, {
  "x": "2022-04-28T01:36:19Z",
  "y": 76
}, {
  "x": "2022-11-04T17:41:55Z",
  "y": 76
}, {
  "x": "2022-05-17T06:26:19Z",
  "y": 52
}, {
  "x": "2022-09-03T21:29:38Z",
  "y": 71
}, {
  "x": "2022-08-27T14:07:09Z",
  "y": 63
}, {
  "x": "2022-11-15T05:11:12Z",
  "y": 72
}, {
  "x": "2022-10-14T09:06:41Z",
  "y": 52
}, {
  "x": "2022-02-01T18:27:41Z",
  "y": 69
}, {
  "x": "2022-06-13T21:20:03Z",
  "y": 60
}, {
  "x": "2022-03-26T01:07:46Z",
  "y": 69
}, {
  "x": "2022-09-01T10:51:37Z",
  "y": 75
}, {
  "x": "2022-08-07T11:27:22Z",
  "y": 75
}, {
  "x": "2022-10-01T14:11:10Z",
  "y": 59
}, {
  "x": "2022-07-10T15:29:19Z",
  "y": 58
}, {
  "x": "2022-09-21T03:07:00Z",
  "y": 57
}, {
  "x": "2022-08-18T21:35:34Z",
  "y": 57
}, {
  "x": "2022-02-22T16:36:16Z",
  "y": 54
}, {
  "x": "2022-11-12T09:08:03Z",
  "y": 58
}, {
  "x": "2022-04-21T01:35:16Z",
  "y": 79
}, {
  "x": "2022-06-26T12:00:26Z",
  "y": 72
}, {
  "x": "2022-03-26T18:49:16Z",
  "y": 79
}, {
  "x": "2021-12-12T12:43:50Z",
  "y": 66
}, {
  "x": "2022-01-11T14:37:35Z",
  "y": 59
}, {
  "x": "2022-08-21T13:12:01Z",
  "y": 62
}, {
  "x": "2022-01-19T16:21:43Z",
  "y": 74
}, {
  "x": "2022-11-12T15:45:56Z",
  "y": 61
}, {
  "x": "2022-05-02T10:00:10Z",
  "y": 68
}, {
  "x": "2022-10-03T05:39:16Z",
  "y": 63
}, {
  "x": "2022-09-07T16:48:35Z",
  "y": 61
}, {
  "x": "2021-12-12T07:58:47Z",
  "y": 60
}, {
  "x": "2022-08-07T14:30:26Z",
  "y": 68
}, {
  "x": "2022-04-23T19:36:33Z",
  "y": 57
}, {
  "x": "2022-11-13T18:21:16Z",
  "y": 51
}, {
  "x": "2021-11-06T00:31:30Z",
  "y": 57
}, {
  "x": "2022-02-18T05:03:42Z",
  "y": 70
}, {
  "x": "2022-05-29T06:07:59Z",
  "y": 69
}, {
  "x": "2021-11-19T23:38:53Z",
  "y": 56
}, {
  "x": "2022-10-25T04:38:56Z",
  "y": 57
}, {
  "x": "2022-05-09T13:26:31Z",
  "y": 56
}, {
  "x": "2022-08-22T01:25:38Z",
  "y": 78
}, {
  "x": "2022-09-13T12:33:13Z",
  "y": 70
}, {
  "x": "2022-03-21T20:58:04Z",
  "y": 51
}, {
  "x": "2022-04-16T10:42:28Z",
  "y": 73
}, {
  "x": "2022-01-17T18:17:12Z",
  "y": 58
}, {
  "x": "2021-12-23T10:26:17Z",
  "y": 79
}, {
  "x": "2021-11-06T15:05:51Z",
  "y": 50
}, {
  "x": "2022-03-07T03:49:19Z",
  "y": 65
}, {
  "x": "2022-06-25T07:42:13Z",
  "y": 56
}, {
  "x": "2021-12-25T05:32:35Z",
  "y": 57
}];

  testData.sort(function(a,b){
    return new Date(b.x) - new Date(a.x);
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
            text: 'Humidity (%)'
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
      text: 'Humidity chart',
    },
    zoom: {
        zoom: {
          wheel: {
            enabled: true
          },
          mode: "x",
          speed: 0.1
        },
        pan: {
          enabled: true,
          mode: "x",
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
      label: 'Humidity',
      data: testData.map(row => row.y),
      borderColor: 'rgb(255, 99, 132)',
      backgroundColor: 'rgba(255, 99, 132, 0.5)',
    },
  ],
};

export function HumidityChart(props) {
    const chartRef = React.useRef(null);

    const handleResetZoom = () => {
      if (chartRef && chartRef.current) {
        chartRef.current.resetZoom();
      }
    };

  return (
    <div>
    <Card withBorder radius='md' shadow='md'>
        <div style={{ width: 540}}>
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
