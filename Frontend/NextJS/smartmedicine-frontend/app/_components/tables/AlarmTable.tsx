import { acknowledgeAlarm } from "@/app/_lib/api/plateAlarmApi";
import { parseThreshold } from "@/app/_lib/utils/thresholdParser";
import { redirect } from "next/navigation";
import { EnvelopeIcon } from "../icons/EnvelopeIcon";
import { EnvelopeOpenIcon } from "../icons/EnvelopeOpenIcon";

export const AlarmTable = async (props: {
    plates: Plate[];
    plateName: boolean;
    url: string;
}) => {
    async function acknowledgeAlarmAction(formData: FormData) {
        "use server";

        const id = Number.parseInt(formData.get("id") as string);
        const value = formData.get("value") === "true";

        await acknowledgeAlarm(id, value);

        redirect(props.url);
    }

    const allAlarms: (
        | { plateId: number; plateName: string; alarm: Alarm }
        | undefined
    )[] = props.plates
        .map((plate) =>
            plate.alarms?.map((alarm) => ({
                plateId: plate.id,
                plateName: plate.name,
                alarm: alarm,
            }))
        )
        .flat()
        .sort((a, b) => b?.alarm.time! - a?.alarm.time!)
        .sort(
            (a, b) =>
                (a?.alarm.acknowledged ? 1 : 0) -
                (b?.alarm.acknowledged ? 1 : 0)
        );

    return (
        <table className="table border-separate border-spacing-y-2">
            <thead>
                <tr>
                    {props.plateName && <th>Plate Name</th>}
                    <th>Time</th>
                    <th>Value</th>
                    <th>Threshold</th>
                    <th>Breached Threshold</th>
                    <th>Actions</th>
                </tr>
            </thead>
            <tbody>
                {allAlarms.map((alarm) => (
                    <tr
                        key={alarm?.alarm.id}
                        className={
                            alarm?.alarm.acknowledged ? "bg-base-300" : ""
                        }
                    >
                        {props.plateName && (
                            <td className="rounded-tl-xl rounded-bl-xl">
                                <a
                                    href={"/plates/" + alarm?.plateId}
                                    className="btn btn-ghost btn-sm"
                                >
                                    {alarm?.plateName}
                                </a>
                            </td>
                        )}
                        <td
                            className={
                                !props.plateName
                                    ? "rounded-tl-xl rounded-bl-xl"
                                    : ""
                            }
                        >
                            {new Date(
                                alarm?.alarm.time! * 1000
                            ).toLocaleString()}
                        </td>
                        <td>{alarm?.alarm.value.toFixed(2)}</td>
                        <td>{alarm?.alarm.threshold}</td>
                        <td>
                            {parseThreshold(alarm?.alarm.breachedThreshold!)}
                        </td>
                        <td className="rounded-tr-xl rounded-br-xl">
                            <form action={acknowledgeAlarmAction}>
                                <input
                                    type="hidden"
                                    name="id"
                                    value={alarm?.alarm.id}
                                />
                                {!alarm?.alarm.acknowledged ? (
                                    <>
                                        <input
                                            type="hidden"
                                            name="value"
                                            value={"true"}
                                        />
                                        <button
                                            type="submit"
                                            className="btn btn-primary btn-sm"
                                        >
                                            <EnvelopeOpenIcon className="!h-4 !w-4 !opacity-100" />
                                            Acknowledge
                                        </button>
                                    </>
                                ) : (
                                    <div
                                        className="tooltip"
                                        data-tip="Reset alarm"
                                    >
                                        <input
                                            type="hidden"
                                            name="value"
                                            value={"false"}
                                        />
                                        <button
                                            type="submit"
                                            className="btn btn-ghost btn-sm opacity-75"
                                        >
                                            <EnvelopeIcon className="!h-4 !w-4 !opacity-100" />
                                        </button>
                                    </div>
                                )}
                            </form>
                        </td>
                    </tr>
                ))}
            </tbody>
        </table>
    );
};
